{
  lib,
  stdenv,
  fetchFromGitHub,
  callPackage,
  rustPlatform,
  cargo,
  rustc,
  pkg-config,
  cmake,
  ninja,
  python3,
  qtshadertools,
  qtbase,
  qtsvg,
  qtwayland,
  qtimageformats,
  kimageformats,
  kcoreaddons,
  lz4,
  xxhash,
  ffmpeg,
  protobuf,
  openal-soft,
  minizip-ng-compat,
  range-v3,
  tl-expected,
  hunspell,
  gobject-introspection,
  rnnoise,
  microsoft-gsl,
  boost,
  pango,
  libpulseaudio,
  tlottie,
  tinyasr,
  tinylid,
  tmath,
  tmarkdown,
  libfido2,
  wallet-engine,
  tdlib,
  tg_owt ? callPackage ./tg_owt.nix { inherit stdenv; },
  wrapQtAppsHook,
  enchant_2,
  geoclue2,
}:

let
  # The fork needs the tinyasr v8 API (tinyasr_set_para / extra session arg).
  # Nixpkgs currently tracks an older revision, so pin the version the fork's
  # Dockerfile builds against. Move this into nixpkgs's tinyasr package once
  # telegram-desktop is updated to a matching tinyasr API.
  tinyasrPinned = tinyasr.overrideAttrs (oldAttrs: {
    version = "0-unstable-2026-12-11";
    src = fetchFromGitHub {
      owner = "dkaraush";
      repo = "tinyasr";
      rev = "bd8e59900de75a18ce1dc0041d6afb703a53c117";
      hash = lib.fakeHash; # TODO: fill after first nix build
    };
  });
in
stdenv.mkDerivation (finalAttrs: {
  pname = "exteraless-desktop";
  # Bump to the release tag version after the next tagged release.
  version = "0.1.0-unstable-2026-12-30";

  src = fetchFromGitHub {
    owner = "Exteraless-Desktop";
    repo = "exteralessDesktop";
    rev = "f8f41f80c65b92d10cc3f21ae6a4959ba885f378";
    fetchSubmodules = true;
    hash = lib.fakeHash; # TODO: fill after first nix build
  };

  cargoRoot = "Telegram/ThirdParty/twidget/rust";
  cargoDeps = rustPlatform.fetchCargoVendor {
    inherit (finalAttrs) pname version src cargoRoot;
    hash = lib.fakeHash; # TODO: fill after first nix build
  };

  nativeBuildInputs = [
    pkg-config
    cargo
    rustc
    rustPlatform.cargoSetupHook
    cmake
    ninja
    python3
    qtshadertools
    gobject-introspection
    wrapQtAppsHook
  ];

  buildInputs = [
    qtbase
    qtsvg
    qtwayland
    qtimageformats
    kimageformats
    lz4
    xxhash
    ffmpeg
    openal-soft
    minizip-ng-compat
    range-v3
    tl-expected
    rnnoise
    tg_owt
    microsoft-gsl
    boost
    libfido2
    (tdlib.override { tde2eOnly = true; })
    tlottie
    tinyasrPinned
    tinylid
    tmath
    tmarkdown
    wallet-engine
    protobuf
    kcoreaddons
    hunspell
    pango
    libpulseaudio
  ];

  cmakeFlags = [
    # Official API credentials used by the Telegram snap build and the fork CI.
    (lib.cmakeFeature "TDESKTOP_API_ID" "611335")
    (lib.cmakeFeature "TDESKTOP_API_HASH" "d524b414d21f4d37f08684c1df41ac9c")
    (lib.cmakeBool "DESKTOP_APP_USE_PACKAGED" true)
    (lib.cmakeBool "DESKTOP_APP_DISABLE_AUTOUPDATE" true)
    (lib.cmakeBool "DESKTOP_APP_DISABLE_CRASH_REPORTS" true)
  ];

  qtWrapperArgs = [
    "--prefix"
    "LD_LIBRARY_PATH"
    ":"
    (lib.makeLibraryPath [
      geoclue2
      enchant_2
      libpulseaudio
    ])
  ];

  meta = {
    description = "Telegram Desktop fork with Ghost Mode, message history and customization";
    longDescription = ''
      Exteraless Desktop is a Telegram Desktop fork with Ghost Mode,
      deleted/edited message history, regex filters, exports and extensive
      interface customization.
    '';
    homepage = "https://github.com/Exteraless-Desktop/exteralessDesktop";
    changelog = "https://github.com/Exteraless-Desktop/exteralessDesktop/releases";
    # Upstream is GPL-3.0-or-later with the OpenSSL linking exception.
    license = lib.licenses.gpl3Plus;
    platforms = lib.platforms.linux;
    mainProgram = "ExteralessDesktop";
    maintainers = [
      {
        name = "ufw";
        email = "claudaiku@pm.me";
        github = "blestafist";
        githubId = 83304856;
      }
    ];
  };
})
