# ectool-r136

[![](https://img.shields.io/badge/powered_by-dsh-4D6BFE?style=flat-square&logo=deepseek&logoColor=white)](https://github.com/deepseek-ai/deepseek-harness)

ChromeOS EC 主机工具 `ectool`，从 Chrome EC 的 R136 分支源码构建。仓库里的
`compat/` 提供了一套最小的 libchrome/libbrillo 兼容层和一个自写的 JSON 解析器，
使 `ectool` 可以在没有 ChromeOS SDK 的 Linux 发行版上编译。

- `ectool.cc` 未修改；`libec` 使用 platform2 的 R136 源码
- 兼容层只覆盖本工具实际用到的接口，不是完整的 libchrome
- 已在使用 Chrome EC（R136 时代固件）的 Chromebook 上验证

## 仓库内容

| 路径 | 用途 |
|---|---|
| `compat/` | libchrome/libbrillo/JSON 兼容头，构建必需 |
| `PKGBUILD` | Arch 本地包定义，`provides=('ectool')` |
| `LICENSES/` | 上游 ChromiumOS 组件的 BSD-3-Clause 全文 |
| `THIRD_PARTY_NOTICES.md` | 第三方组件与商标说明 |

## 来源

| 组件 | 仓库/分支 | 提交 |
|---|---|---|
| ectool 源码 | [`chromiumos/platform/ec`](https://chromium.googlesource.com/chromiumos/platform/ec)，`firmware-ec-R136-16238.2.B-main` | `0654d51`（2025-08-01） |
| libec 源码 | [`chromiumos/platform2`](https://chromium.googlesource.com/chromiumos/platform2)，`release-R136-16238.B` | `fb28012`（2025-05-27） |

## 许可

本项目使用 BSD-3-Clause（见 `LICENSE`）。上游 ChromiumOS EC 与 platform2
同样是 BSD-3-Clause，版权归 The ChromiumOS Authors，全文见 `LICENSES/`。
分发的二进制包含上述组件的代码，第三方声明见 `THIRD_PARTY_NOTICES.md`。

## 构建依赖

- Arch：`clang`、`libusb`、`base-devel`、`fakeroot`
- 必须用 clang：GCC 16 不接受 `ectool.cc` 中的 C99 指定初始化数组

## 构建步骤

### 1. 取源码

```bash
git clone --depth 1 --branch firmware-ec-R136-16238.2.B-main --filter=blob:none \
  --sparse https://chromium.googlesource.com/chromiumos/platform/ec sources/ec-r136
git -C sources/ec-r136 sparse-checkout set \
  util include common board/host chip/host core builtin fuzz test power driver cts

git clone --depth 1 --branch release-R136-16238.B --filter=blob:none --sparse \
  https://chromium.googlesource.com/chromiumos/platform2 sources/platform2-r136
git -C sources/platform2-r136 sparse-checkout set libec common-mk
```

### 2. 生成版本头

```bash
mkdir -p build/host
(cd sources/ec-r136 && REPRODUCIBLE_BUILD=1 BOARD=host ./util/getversion.sh) \
  > build/host/ec_version.h
```

### 3. 编译

```bash
EC=sources/ec-r136
LIBEC=sources/platform2-r136
C=compat
OUT=build/obj
FLAGS="-std=gnu++23 -O2 -Wno-c99-designator -Wno-address-of-packed-member \
-Wno-format-security -include stddef.h -DCHIP=host -DOUTDIR=build/host \
-DBOARD_TASKFILE=board/host/ec.tasklist \
-I $C -I $EC -I $EC/util -I $EC/include -I build/host \
-I $EC/chip/host -I $EC/board/host -I $EC/fuzz -I $EC/test -I $LIBEC \
-I /usr/include/libusb-1.0 -DCHROMIUM_EC -DHOST_TOOLS_BUILD"

mkdir -p "$OUT"
for src in util/ectool.cc util/ectool_keyscan.cc util/ec_flash.cc \
           util/ectool_i2c.cc util/ectool_pdc_trace.cc util/ectool_pdc_pcap.cc \
           util/comm-host.cc util/comm-dev.cc util/comm-lpc.cc util/comm-i2c.cc \
           util/comm-usb.cc util/misc_util.cc util/lock/file_lock.cc \
           util/lock/gec_lock.cc util/lock/android.cc; do
  clang++ $FLAGS -c "$EC/$src" -o "$OUT/$(basename "$src").o" || exit 1
done
clang++ $FLAGS -x c++ -c "$EC/common/crc.c" -o "$OUT/crc.cc.o" || exit 1

for src in add_entropy_command.cc rand_num_command.cc versions_command.cc \
           flash_protect_command.cc mkbp_event.cc i2c_passthru_command.cc \
           fingerprint/fp_encryption_status_command.cc fingerprint/fp_frame_command.cc \
           ec_panicinfo.cc; do
  clang++ $FLAGS -c "$LIBEC/libec/$src" \
    -o "$OUT/libec_$(echo "$src" | tr '/' '_').o" || exit 1
done

clang++ -O2 -o build/ectool "$OUT"/*.o -lusb-1.0 -pthread
```

### 4. 打包与安装（Arch）

```bash
mkdir -p dist
PKGDEST=dist makepkg -f
sudo pacman -U --noconfirm dist/ectool-r136-*.pkg.tar.zst
sudo pacman -R ectool-r136
```

其它发行版可直接安装二进制：

```bash
sudo install -m755 build/ectool /usr/local/bin/ectool
```

## 验证

```bash
sudo ectool version
sudo ectool flashprotect
sudo ectool console
sudo ectool panicinfo
```

## 已知差异

- `compat/libchrome` 是自写的最小 JSON 解析器；`bcfg get` 正常，`bcfg set/search`
  未实测。
- 所有命令需要 root（`/dev/cros_ec` 权限为 root 600）；无驱动时可用
  `--interface=lpc`。
- 兼容层只覆盖本工具实际用到的 base/brillo 接口，不是完整的 libchrome。
