{
	description = "waypoint";

	inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

	outputs = { nixpkgs, ... }:
	let
		system = "x86_64-linux";
		pkgs = nixpkgs.legacyPackages.${system};
	in {
		devShells.${system}.default = pkgs.mkShell {
			nativeBuildInputs = with pkgs; [ meson ninja ];
			buildInputs = with pkgs; [ wlroots_0_20 wayland pixman ];
		};
	};
}
