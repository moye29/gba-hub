.PHONY: all
all:
	cp "$(BLOCKSDS)/templates/rom_arm9_only/icon.gif" icon.gif
	$(MAKE) -f "$(BLOCKSDS)/templates/rom_arm9_only/Makefile" NAME=GBAHub GAME_TITLE="GBA Hub" GAME_SUBTITLE=Pearl GAME_AUTHOR="GBA Hub"
