{
  description = "ZMK user config: Linux/macOS build environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

    # Must match the zephyr revision in zmk/app/west.yml (ZMK main).
    zephyr.url = "github:zmkfirmware/zephyr/v4.1.0+zmk-fixes";
    zephyr.flake = false;

    zephyr-nix.url = "github:nix-community/zephyr-nix";
    zephyr-nix.inputs.zephyr.follows = "zephyr";
    zephyr-nix.inputs.nixpkgs.follows = "nixpkgs";
  };

  outputs = { nixpkgs, zephyr-nix, ... }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" "x86_64-darwin" "aarch64-darwin" ];
      forAllSystems = nixpkgs.lib.genAttrs systems;
    in
    {
      devShells = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          zephyr = zephyr-nix.packages.${system};
        in
        {
          default = pkgs.mkShellNoCC {
            packages = [
              zephyr.pythonEnv # provides west and Zephyr's Python deps
              (zephyr.sdk-0_17.override { targets = [ "arm-zephyr-eabi" ]; })
              pkgs.cmake
              pkgs.ninja
              pkgs.dtc
              pkgs.protobuf # protoc for ZMK Studio (nanopb)
              pkgs.tio # serial console for USB logging
            ];

            # Do not set ZEPHYR_BASE; west resolves it from the workspace.
            env.PYTHONPATH = "${zephyr.pythonEnv}/${zephyr.pythonEnv.sitePackages}";
          };
        });
    };
}
