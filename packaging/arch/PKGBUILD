# Maintainer: ufw <claudaiku@pm.me>

_pkgname=exteraless-desktop
pkgname="$_pkgname-bin"
pkgver=0.1.0pre.6
pkgrel=1
pkgdesc="Telegram Desktop client with Ghost Mode, message history and customization"
arch=('x86_64')
url="https://github.com/Exteraless-Desktop/exteralessDesktop"
license=('GPL-3.0-or-later WITH OpenSSL-exception')
depends=(
  'cairo'
  'fontconfig'
  'freetype2'
  'glib2'
  'glibc'
  'hicolor-icon-theme'
  'pango'
)
optdepends=(
  'enchant: spellcheck dictionaries'
  'geoclue: geoinformation support'
  'webkit2gtk-4.1: embedded browser features'
  'xdg-desktop-portal: desktop integration'
)
provides=("$_pkgname=$pkgver")
conflicts=("$_pkgname")
options=('!strip')

# The Arch packaging workflow pins these values when a release is published.
# pkgver is the tag without the leading v; keep pre-release suffixes ahead of
# the final tag in pacman version ordering (0.1.0pre.1 < 0.1.0).
_tag='v0.1.0-pre.6'
_commit='f60405d485fbfe508a31cf8a2340a36f43dbfef3'
_repo='Exteraless-Desktop/exteralessDesktop'
_asset='ExteralessDesktop-Linux-x64-Release.tar.xz'
_raw="https://raw.githubusercontent.com/${_repo}/${_commit}"

source=(
  "${_tag}-${_asset}::https://github.com/${_repo}/releases/download/${_tag}/${_asset}"
)
# Cached downloads must have distinct names when their content changes.
for _resource in \
  Telegram/Resources/art/icon{16,32,48,64,128,256,512}{,@2x}.png \
  Telegram/Resources/icons/tray_monochrome{,_attention,_mute}.svg \
  lib/xdg/com.exteraless.desktop.{desktop,service,metainfo.xml}
do
  source+=("${_commit}-${_resource##*/}::${_raw}/${_resource}")
done
unset _resource
sha256sums=(
  'f63e70080658aa683765714c310b0dd1d8094e1a53a21b32281ddd8519a5555e'
  'caa958b7ee454db2790f39ce1089031265fa050a9963ca1d94a403d3338d1b0f'
  '8da18f949e4f96dd9b9d18281852c634e90d9b2f7a7100692f18f63cb1e474e3'
  '8da18f949e4f96dd9b9d18281852c634e90d9b2f7a7100692f18f63cb1e474e3'
  '25c8a5f9de468958acc82b8922334240b32942f0616060625038209b85706980'
  '248989867373421c87cdb021ca9d04108b7d30278bac42dac86ec08d63d3d5e5'
  '003099c62856ceaf3b444bb9814415e6c9b33f623686cce1fee2b171c7289393'
  '25c8a5f9de468958acc82b8922334240b32942f0616060625038209b85706980'
  '0d2600c69c333cb46f1e0ebbd059e6c64dbf76998a9df584d306a994e60cd095'
  '0d2600c69c333cb46f1e0ebbd059e6c64dbf76998a9df584d306a994e60cd095'
  'bc18cf6317e94ab91b447896861c2ff94ee24273c0c6a6aeb00096f1e0394a8e'
  'bc18cf6317e94ab91b447896861c2ff94ee24273c0c6a6aeb00096f1e0394a8e'
  '559bc11bc19f1a380932aa924b83c6108df8b5b62a07d88a35c1cfa7c04d8cfb'
  '559bc11bc19f1a380932aa924b83c6108df8b5b62a07d88a35c1cfa7c04d8cfb'
  'b47f828052b8abc1720f5f2db2f19a4987a5b7176ab75fe6190a01fd0a0e39f1'
  '6b9da469c1feadedc03fa2fa7953255d242a72cc630ce05757b7b673297e5ed3'
  '2b67ee19839dbbb9f57f2d7433fd6dc1059634d6d081c5e4c422c14f53fcfcc7'
  'efa1439bd60b58db7b755f5d21be854ea686a0e1e2f1aa6e43bf35c083ee72fc'
  '4f34d000e9d873fc6ff5d2230ae5828c3846d52b03a05117e255bec92923c545'
  '6322b7d83ae7f1703c223ec84a4c59a68f4c1af24db14e4907c23ae21a2b0e88'
  '696e91f1b2eae2a3d7d49c735c59cb03311d9b7bfd9276c02e18d26afeed29d6'
)

package() {
  local prefix="$srcdir/$_commit-"
  install -Dm755 "$srcdir/ExteralessDesktop/ExteralessDesktop" \
    "$pkgdir/usr/bin/ExteralessDesktop"

  install -Dm644 "${prefix}com.exteraless.desktop.desktop" \
    "$pkgdir/usr/share/applications/com.exteraless.desktop.desktop"
  install -Dm644 "${prefix}com.exteraless.desktop.metainfo.xml" \
    "$pkgdir/usr/share/metainfo/com.exteraless.desktop.metainfo.xml"

  install -d "$pkgdir/usr/share/dbus-1/services"
  sed 's|@CMAKE_INSTALL_FULL_BINDIR@|/usr/bin|' \
    "${prefix}com.exteraless.desktop.service" \
    > "$pkgdir/usr/share/dbus-1/services/com.exteraless.desktop.service"

  local size
  for size in 16 32 48 64 128 256 512; do
    install -Dm644 "${prefix}icon${size}.png" \
      "$pkgdir/usr/share/icons/hicolor/${size}x${size}/apps/com.exteraless.desktop.png"
    install -Dm644 "${prefix}icon${size}@2x.png" \
      "$pkgdir/usr/share/icons/hicolor/${size}x${size}@2/apps/com.exteraless.desktop.png"
  done

  install -Dm644 "${prefix}tray_monochrome.svg" \
    "$pkgdir/usr/share/icons/hicolor/symbolic/apps/com.exteraless.desktop-symbolic.svg"
  install -Dm644 "${prefix}tray_monochrome_attention.svg" \
    "$pkgdir/usr/share/icons/hicolor/symbolic/apps/com.exteraless.desktop-attention-symbolic.svg"
  install -Dm644 "${prefix}tray_monochrome_mute.svg" \
    "$pkgdir/usr/share/icons/hicolor/symbolic/apps/com.exteraless.desktop-mute-symbolic.svg"
}
