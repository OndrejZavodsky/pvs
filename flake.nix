{
  description = "ESP-IDF v6.1 FHS Development Environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";
    pkgs = import nixpkgs {inherit system;};

    fhs = pkgs.buildFHSEnv {
      name = "esp-idf-fhs";
      targetPkgs = pkgs:
        with pkgs; [
          git
          wget
          gnumake
          flex
          bison
          gperf
          pkg-config
          cmake
          ninja
          ncurses
          python3
          python3Packages.pip
          python3Packages.virtualenv
          unzip
          which
          libusb1
          systemd
          zlib
          openocd
        ];
      profile = ''
        export IDF_PATH="$PWD/esp-idf"
        if [ -d "$IDF_PATH" ]; then
          export PATH="$IDF_PATH/components/esptool_py/esptool:$PATH"
        fi
        echo "ESP-IDF v6.1 FHS Environment Loaded"
      '';
    };
  in {
    devShells.${system}.default = fhs.env;
  };
}
