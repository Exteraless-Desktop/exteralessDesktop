"""Verify a published GitHub release and refresh the Arch recipe pins."""

import hashlib
import json
import os
from pathlib import Path
import re
import subprocess


def api(endpoint):
    return json.loads(subprocess.check_output(["gh", "api", endpoint]))


def is_published(release):
    return release["draft"] is False and bool(release["published_at"])


def checksum(url):
    # Hash the public file as it downloads, without extracting the archive.
    command = ["curl", "-fsSL", "--proto", "=https", "--proto-redir", "=https", url]
    with subprocess.Popen(command, stdout=subprocess.PIPE) as download:
        digest = hashlib.file_digest(download.stdout, "sha256").hexdigest()
        if download.wait():
            raise SystemExit(f"Could not download {url}")
    return digest


def replace_field(recipe, pattern, replacement):
    recipe, count = re.subn(pattern, replacement, recipe, flags=re.MULTILINE)
    if count != 1:
        raise SystemExit(f"Expected exactly one PKGBUILD field matching {pattern}")
    return recipe


def main():
    repo = os.environ["GITHUB_REPOSITORY"]
    event_name = os.environ["GITHUB_EVENT_NAME"]
    event = json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text())
    if event_name == "release":
        if event["action"] != "published" or not is_published(event["release"]):
            raise SystemExit("Expected a published release event")
        tag = event["release"]["tag_name"]
    elif event_name == "workflow_dispatch":
        tag = event["inputs"]["tag"]
    else:
        raise SystemExit("Expected a release or manual dispatch")

    version = re.fullmatch(r"v([0-9]+\.[0-9]+\.[0-9]+)(?:-(pre\.[0-9]+))?", tag)
    if not version:
        raise SystemExit("Expected a tag like v1.2.3 or v1.2.3-pre.1")
    pkgver = version[1] + (version[2] or "")

    release = api(f"repos/{repo}/releases/tags/{tag}")
    if release["tag_name"] != tag or not is_published(release):
        raise SystemExit("The tag must have a published GitHub release")
    if event_name == "release" and release["id"] != event["release"]["id"]:
        raise SystemExit("The published release no longer matches the event")

    # The explicit tag namespace excludes branches with the same name.
    commit = api(f"repos/{repo}/commits/tags/{tag}")["sha"]
    if not re.fullmatch(r"[a-f0-9]{40}", commit):
        raise SystemExit("Expected a full commit SHA for the release tag")
    if event_name == "release" and (
        os.environ["GITHUB_REF"] != f"refs/tags/{tag}"
        or os.environ["GITHUB_SHA"] != commit
    ):
        raise SystemExit("The release tag no longer matches the event")

    name = "ExteralessDesktop-Linux-x64-Release.tar.xz"
    archive = f"https://github.com/{repo}/releases/download/{tag}/{name}"
    assets = [asset for asset in release["assets"] if asset["name"] == name]
    if len(assets) != 1 or assets[0]["state"] != "uploaded":
        raise SystemExit(f"Expected one uploaded {name} release asset")
    asset = assets[0]
    digest = re.fullmatch(r"sha256:([a-f0-9]{64})", asset["digest"] or "")
    if not digest or asset["browser_download_url"] != archive:
        raise SystemExit("Expected the GitHub asset URL and a SHA-256 digest")

    path = Path(__file__).with_name("PKGBUILD")
    recipe = path.read_text()
    recipe = replace_field(recipe, r"^pkgver=.*$", f"pkgver={pkgver}")
    recipe = replace_field(recipe, r"^pkgrel=.*$", "pkgrel=1")
    recipe = replace_field(recipe, r"^_tag=.*$", f"_tag='{tag}'")
    recipe = replace_field(recipe, r"^_commit=.*$", f"_commit='{commit}'")
    # Expand sources from the trusted main-branch recipe with the validated pins.
    sources = subprocess.check_output(
        ["bash", "-ec", 'source /dev/stdin; printf "%s\\n" "${source[@]}"'],
        input=recipe,
        text=True,
    ).splitlines()
    raw_prefix = f"https://raw.githubusercontent.com/{repo}/{commit}/"
    if sources[:1] != [f"{tag}-{name}::{archive}"] or len(sources) < 2:
        raise SystemExit("Unexpected PKGBUILD source URLs")
    resources = []
    for source in sources[1:]:
        filename, _, url = source.partition("::")
        expected = f"{commit}-{url.rsplit('/', 1)[-1]}"
        if not url.startswith(raw_prefix) or filename != expected:
            raise SystemExit("Unexpected PKGBUILD resource URL")
        resources.append(url)

    archive_digest = checksum(archive)
    if archive_digest != digest[1]:
        raise SystemExit(f"GitHub digest does not match the downloaded {name}")
    checksums = [archive_digest, *(checksum(url) for url in resources)]
    block = "sha256sums=(\n" + "".join(f"  '{value}'\n" for value in checksums) + ")"
    recipe = replace_field(recipe, r"^sha256sums=\(\n[\s\S]*?^\)", block)
    path.write_text(recipe)
    print(tag)


if __name__ == "__main__":
    main()
