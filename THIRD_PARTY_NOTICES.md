# Third-party notices

This repository builds `ectool` from ChromiumOS sources and ships a binary built
from them. The following components are included or linked.

## ChromiumOS Embedded Controller (`platform/ec`)

- Source: `https://chromium.googlesource.com/chromiumos/platform/ec`
- Branch: `firmware-ec-R136-16238.2.B-main`, commit `0654d51`
- License: BSD-3-Clause, Copyright 2010 The ChromiumOS Authors
- Files copied into this repository:
  - `compat/chromeos/ec/ec_commands.h`
  - `compat/chromeos/ec/panic_defs.h`
  - `compat/chromeos/ec/cros_ec_dev.h`
- Full license text: `LICENSES/BSD-3-Clause-ChromiumOS-EC`

The `ectool` sources are not vendored here; see `README.md` for fetching them.

## ChromiumOS platform2 (`libec`)

- Source: `https://chromium.googlesource.com/chromiumos/platform2`
- Branch: `release-R136-16238.B`, commit `fb28012`
- License: BSD-3-Clause, Copyright 2014 The ChromiumOS Authors
- Usage: compiled into the binary in `dist/`
- Full license text: `LICENSES/BSD-3-Clause-ChromiumOS-platform2`

## libusb

- License: LGPL-2.1-or-later
- Usage: dynamically linked at runtime, not redistributed here.

## Trademarks

ChromiumOS, ChromeOS, and Chrome are trademarks of Google LLC. This project is
not affiliated with or endorsed by Google.
