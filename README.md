# zmk-config

Personal ZMK user config: keymaps, settings and firmware builds. Keyboard
hardware lives in separate modules, pulled in by `config/west.yml`:

- Cornix: [junyeongh/zmk-config-cornix](https://github.com/junyeongh/zmk-config-cornix)

GitHub Actions builds every target in `build.yaml` on push.

## Local build: Linux / macOS with Nix

The flake provides west, Zephyr's Python deps, the Zephyr SDK 0.17 (ARM),
cmake, ninja, dtc, protoc and tio. Nothing else needs installing.

```sh
nix develop          # or: direnv allow (uses .envrc)
nix flake lock       # first time only; commit flake.lock
```

`zmk-config-cornix` is expected as a sibling clone (`../zmk-config-cornix`).
West skips downloading it, so builds always use your local copy.

```sh
# set up the west workspace inside this repo (once)
west init -l config
west config manifest.group-filter -- -local-modules
west update --narrow -o=--depth=1
west zephyr-export

# build one target; the board, shield and snippet come from build.yaml
west build -s zmk/app -d build/cornix_right -b e73_2g4m08s1c/nrf52840/zmk \
  -- -DSHIELD=cornix_right \
     -DZMK_CONFIG="$PWD/config" \
     -DZMK_EXTRA_MODULES="$PWD/../zmk-config-cornix"

west build -s zmk/app -d build/cornix_dongle -b xiao_ble//zmk -S studio-rpc-usb-uart \
  -- -DSHIELD=cornix_dongle \
     -DZMK_CONFIG="$PWD/config" \
     -DZMK_EXTRA_MODULES="$PWD/../zmk-config-cornix"
```

The firmware is `build/<name>/zephyr/zmk.uf2`. To flash, double-tap reset to
enter the bootloader and copy the `.uf2` to the drive that appears.

ZMK Studio and `tio` talk to the board over USB serial, which needs your user
in the `dialout` group (NixOS: `users.users.<name>.extraGroups = [ "dialout" ];`).

## Local build: Windows

Same west commands from a Python venv with west installed. Studio builds need
nanopb's `protoc` wrapper run through the venv's Python:

```
-DPROTOBUF_PROTOC_EXECUTABLE="<ws>/.venv/Scripts/python.exe;<ws>/modules/lib/nanopb/generator/protoc"
```
