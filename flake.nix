{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    {
      self,
      nixpkgs,
      flake-utils,
    }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
      in
      {
        packages = {
          default = pkgs.callPackage ./. { };
        };

        devShells = {
          default = pkgs.mkShell {
            packages = with pkgs; [
              glslang
              spirv-tools
              meson
              ninja
              pkg-config
              sdl3
              flac
              gzip
              libmpg123
              libopus
              libvorbis
              libx11
              libjack2
              opusfile
              vulkan-loader
              llvmPackages_19.clang-tools
              cmake
              curl
            ]
            ++ lib.optionals stdenv.hostPlatform.isDarwin [
              moltenvk
              vulkan-headers
            ];
          };
        };
      }
    );
}
