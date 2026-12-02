pkgname=ectool-r136
pkgver=r136.0654d51
pkgrel=1
pkgdesc="ChromeOS EC host tool built from R136 with a minimal libchrome/libbrillo compatibility layer"
arch=('x86_64')
url="https://chromium.googlesource.com/chromiumos/platform/ec"
license=('BSD-3-Clause')
depends=('libusb')
provides=('ectool')
conflicts=('chromium-ectool')

package() {
  install -Dm755 "$startdir/build/ectool" "$pkgdir/usr/bin/ectool"
}
