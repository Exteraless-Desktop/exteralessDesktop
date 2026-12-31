# Packaging

Draft packaging files for Linux distributions:

- `arch/PKGBUILD` — AUR binary package `exteraless-desktop-bin`;
- `nix/package.nix` — nixpkgs-style source package `exteraless-desktop`;
- `nix/tg_owt.nix` — helper copy of nixpkgs' `tg_owt` package for standalone builds.

These files have not been built by the repository maintainers yet. Test them on
the target distribution before publishing.

## Updating for a new release

The **Update Arch package** workflow opens a packaging PR when a
GitHub release is published, including prereleases. The tagged commit must
contain the workflow for automatic runs. To process an older tag or retry a
run, dispatch the workflow from `main` with the exact published release tag
(`v1.2.3` or `v1.2.3-pre.1`). The release must include
`ExteralessDesktop-Linux-x64-Release.tar.xz` and its GitHub SHA-256 digest.
The workflow verifies the archive against that digest, pins the other sources
to the release tag's full commit SHA, and regenerates `.SRCINFO`. It skips
versions already packaged on `main`. `makepkg` uses the versions and checksums
from the reviewed PR; downloaded filenames are pinned as well so older cached
downloads do not interfere with an upgrade.

The workflow creates a branch under `automation/arch-package/` for the release
and uses `GITHUB_TOKEN` with `contents: write` and `pull-requests: write`. A repository
admin must enable **Settings → Actions → General → Allow GitHub Actions to
create and approve pull requests** (currently disabled). A maintainer may
need to approve PR checks from the PR page. Releases published using another
workflow's `GITHUB_TOKEN` do not trigger this workflow; dispatch it manually
for those releases. AUR publication is a separate step after review and merge.

For `nix/package.nix`, update `rev`, `version` and the three hashes marked
`lib.fakeHash`. The nix build error prints the correct `got: sha256-...` hash
after each failed fetch.

## Publishing to AUR (Arch Linux)

Create the package directory and copy the Arch files into it:

```bash
mkdir exteraless-desktop-bin && cd exteraless-desktop-bin
cp /path/to/repo/packaging/arch/{PKGBUILD,.SRCINFO} .
```

Test the package locally on Arch/EndeavourOS:

```bash
makepkg -si
namcap PKGBUILD
```

Then publish it to the AUR (requires an AUR account and an uploaded SSH key):

```bash
git clone ssh://aur@aur.archlinux.org/exteraless-desktop-bin.git
cd exteraless-desktop-bin
cp /path/to/repo/packaging/arch/{PKGBUILD,.SRCINFO} .
git add PKGBUILD .SRCINFO
git commit -m "Update exteraless-desktop-bin"
git push
```

The AUR only stores `PKGBUILD` and `.SRCINFO`; do not commit built packages
or source archives.

## Publishing to nixpkgs (NixOS)

### 1. Fill hashes and test locally

`packaging/nix/package.nix` contains `lib.fakeHash` placeholders for:

- the `Exteraless-Desktop/exteralessDesktop` source with submodules;
- the vendored cargo dependencies of `Telegram/ThirdParty/twidget/rust`;
- the pinned `tinyasr` revision.

On a machine with Nix and a `<nixpkgs>` channel/registry entry:

```bash
cd /path/to/repo
nix-build -E 'with import <nixpkgs> {}; callPackage ./packaging/nix/package.nix {}'
```

After Nix reports the real hash, replace the corresponding `lib.fakeHash` and
repeat until the package builds. Then run it with:

```bash
./result/bin/ExteralessDesktop
```

### 2. Prepare a nixpkgs checkout

Fork `NixOS/nixpkgs`, create a branch, and add:

- `pkgs/by-name/ex/exteraless-desktop/package.nix` — copy of
  `packaging/nix/package.nix`;
- optionally move `tg_owt.nix` to `pkgs/by-name/tg/tg_owt/package.nix` and
  drop the `tg_owt ? callPackage ./tg_owt.nix ...` default argument. That makes
  `tg_owt` available to both `telegram-desktop` and `exteraless-desktop`; the
  existing `telegram-desktop` package can then reuse it instead of its private
  copy.

The fork needs `tinyasr` revision `bd8e59900de75a18ce1dc0041d6afb703a53c117`
(the v8 API). The package overrides the nixpkgs `tinyasr` attribute for now;
if reviewers ask to update the global `pkgs/by-name/ti/tinyasr/package.nix`,
check whether `telegram-desktop` in nixpkgs can be updated to the same API at
the same time.

### 3. Maintainer metadata

The package currently has an inline maintainer entry (`ufw` /
`blestafist`). For nixpkgs, add yourself to `maintainers/maintainer-list.nix`
if you are not already there, then replace the inline entry with
`lib.maintainers.<handle>`.

### 4. Check and open a pull request

```bash
nixfmt pkgs/by-name/ex/exteraless-desktop/package.nix
nix-build -A exteraless-desktop
nixpkgs-review pr <PR-number>   # after opening the PR
```

Commit message convention:

```text
exteraless-desktop: init at 0.1.0-unstable-2026-12-30
```

Open a PR against `NixOS/nixpkgs` describing the package, the source revision
and the build test result. nixpkgs requires a tested build on Linux and a
maintainer who will respond to update/breakage issues.
