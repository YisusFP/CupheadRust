TARGET = CupheadRustPSP
OBJDIR := obj
PC = ../../shared
ISLE = lang forest_enemy_fx tree_enemy_fx tree_enemy_fx_parts atlas_text render_end render_end_blimp render_tree title_menu bitmap_font menu_profile intro_cutscene worldmap worldmap2 worldmap_entry worldmap_card house_tutorial shop_scene equip_menu equip_menu_render render_mausoleum render_shmup_tutorial render_dice_gate
ISLE_OBJS = $(addprefix $(OBJDIR)/isle_,$(addsuffix .o,$(ISLE)))
DRAW = forest forest_enemies tree_enemies player ui weapons veggies slime frogs flower blimp blimp_bg blimp_objects devil devil_bg clown baroness djimmi grim bee wally pirate mouse mermaid robot sally train circus circus_actors circus_fx mountain mountain_actors mountain_fx mountain_fx_actors
SHARED = $(addprefix $(OBJDIR)/shared_,$(addsuffix .o,$(DRAW)))
FRONT = $(addprefix $(OBJDIR)/,campaign.o port_credits.o island_map.o island_results.o pause.o controls.o)
OBJS = $(addprefix $(OBJDIR)/,diagnostic.o loading.o) $(FRONT) $(ISLE_OBJS) $(addprefix $(OBJDIR)/,main.o gu_backend.o gu_assets.o gu_world.o tree_windows.o fight_audio.o weapon_audio.o audio.o sound_bank.o input.o \
       psp_core_bridge.o island_ffi.o) $(SHARED) $(OBJDIR)/libcuphead_core_psp.a


VERSION := $(shell tr -d '\r\n' < ../../VERSION 2>/dev/null || echo 0.0.0)
GIT_SHA := $(shell git rev-parse --short HEAD 2>/dev/null || echo nogit)
GIT_DIRTY := $(shell git diff --quiet 2>/dev/null || echo -dirty)

INCDIR = . ../../shared ../../third_party/stb
CFLAGS = -O2 -G0 -Wall -ffunction-sections -fdata-sections -MMD -MP
CXXFLAGS = -std=gnu++17 -fno-exceptions -fno-rtti -DCUPHEAD_PSP_OPT -DCUPHEAD_VERSION_STR=\"$(VERSION)\" -DCUPHEAD_GIT_SHA=\"$(GIT_SHA)$(GIT_DIRTY)\"
ASFLAGS = $(CFLAGS)

LIBS = -llz4 -lpspgu -lpspaudio -lpspctrl -lpspdisplay -lpspge -lpsprtc -lpsppower -lstdc++ -lm

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Cuphead Port v$(VERSION)
ifneq ($(wildcard ICON0.PNG),)
PSP_EBOOT_ICON = ICON0.PNG
endif
ifneq ($(wildcard PIC1.PNG),)
PSP_EBOOT_PIC1 = PIC1.PNG
endif
PSP_FW_VERSION = 660

ifeq ($(DEV),1)
TARGET = CupheadRustDev
OBJDIR := obj/dev
PSP_EBOOT_TITLE = Cuphead Port Dev v$(VERSION)
CXXFLAGS += -DCUPHEAD_PSP_DEV
endif

ifeq ($(LIVE),1)
TARGET = CupheadLive
OBJDIR := obj/live
BUILD_PRX = 1
EXTRA_TARGETS =
CXXFLAGS += -DCUPHEAD_PSP_DEV -DCUPHEAD_LIVE
ifeq ($(LIVE_ME),1)
OBJDIR := obj/live-me
LAB ?= /mnt/d/CupheadProyecto/LabME
INCDIR += $(LAB)/include $(LAB)/mist
CXXFLAGS += -DCUPHEAD_LIVE_ME
LIBS += -lpspkubridge
OBJS += $(addprefix $(OBJDIR)/,mapper.o me-mist.o me-mist-kcall.o me-mist-utils.o)
endif
endif

PSPSDK := $(shell psp-config --pspsdk-path)
CORE_LIB := ../../core/target/mipsel-sony-psp/release/libcuphead_core.a

include $(PSPSDK)/lib/build.mak

EXTRA_CLEAN += $(patsubst %.o,%.d,$(filter %.o,$(OBJS)))
$(OBJDIR):
	mkdir -p $@
$(OBJDIR)/main.o $(OBJDIR)/port_credits.o: ../../VERSION
$(filter %.o,$(OBJS)): Makefile | $(OBJDIR)
$(OBJDIR)/%.o: %.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(OBJDIR)/%.o: %.S | $(OBJDIR)
	$(CC) $(ASFLAGS) -c $< -o $@

.isle/stamp: Makefile stage_isle.py pack_native_fonts.py $(addprefix $(PC)/,$(addsuffix .cpp,$(ISLE))) $(wildcard $(PC)/*.h)
	python3 stage_isle.py $(ISLE)
$(FRONT): .isle/stamp
$(FRONT) $(ISLE_OBJS): CXXFLAGS += -DSoundBank=IsleBank -DInputTracker=IsleTracker -DFrameInput=IsleFrame
$(ISLE_OBJS): $(OBJDIR)/isle_%.o: .isle/stamp
	$(CXX) $(CXXFLAGS) -c .isle/$*.cpp -o $@
.PHONY: scenes
scenes: $(ISLE_OBJS) $(SHARED)


# EABI sends binary float arguments in f12/f13. Rust O32 reads f12/f14.
# Keep Rust builtins private so the C++ callers resolve to PSPSDK libm.
$(OBJDIR)/libcuphead_core_psp.a: $(CORE_LIB) Makefile | $(OBJDIR)
	rm -rf $(OBJDIR)/.core_objs && mkdir -p $(OBJDIR)/.core_objs
	cd $(OBJDIR)/.core_objs && psp-ar x $(abspath $(CORE_LIB))
	python3 -c 'import glob, struct; \
	[ (lambda f: (h := bytearray(f.read(52)), \
	  struct.pack_into("<I", h, 36, (struct.unpack_from("<I", h, 36)[0] & ~0x00fff00c) | 0x10a23001), \
	  f.seek(0), f.write(h), f.close()))(open(p, "r+b")) for p in glob.glob("$(OBJDIR)/.core_objs/*.o") ]'
	for o in $(OBJDIR)/.core_objs/*.o; do \
		psp-objcopy --redefine-sym atan2f=__o32_atan2f --redefine-sym fmodf=__o32_fmodf \
			--redefine-sym powf=__rust_o32_powf --redefine-sym fminf=__rust_o32_fminf --redefine-sym fmaxf=__rust_o32_fmaxf \
			--remove-section=.MIPS.abiflags --remove-section=.mdebug.abi32 "$$o" "$$o.tmp" && mv "$$o.tmp" "$$o"; \
	done
	rm -f $@
	psp-ar rcs $@ $(OBJDIR)/.core_objs/*.o
	rm -rf $(OBJDIR)/.core_objs

# Los tipos de audio del PC no participan en el render de PSP.
$(SHARED) $(addprefix $(OBJDIR)/,gu_world.o gu_assets.o tree_windows.o): CXXFLAGS += -DSoundBank=PcBank -DSoundClip=PcClip -DAudioEngine=PcAudio -DVoice=PcVoice -DMusicStream=PcMusic
# newlib usa long para int32_t. Ajuste local para la deduccion de std::max.
$(OBJDIR)/shared_player.o: $(PC)/render_player.cpp
	sed 's|#include "render_anim.h"|#include "$(PC)/render_anim.h"|;s/std::max(0, state.hp - 4)/std::max<int>(0, state.hp - 4)/' $< | $(CXX) $(CXXFLAGS) -x c++ -c - -o $@

# El enum privado de PC ubica el arroyo en 19, pero el atlas actual coloca las mascaras
# en 19..22 y el arroyo en 23. Vincular el dibujo PSP a los nombres generados.
$(OBJDIR)/shared_slime.o: $(PC)/render_slime.cpp
	sed 's|#include "render_anim.h"|#include "$(PC)/render_anim.h"|;s/^    SG_STREAM,/    SG_STREAM = BG_STREAM,/;s/^    SG_LIGHT_A,.*/    SG_LIGHT_A = LIGHT_RAY_MASK_A,/' $< | $(CXX) $(CXXFLAGS) -x c++ -c - -o $@

# Los jefes de la Isla 2 repiten mucho las mismas llamadas de dibujo: con Beppi, -Os quita 20 KB que harian falta para texturas.
$(OBJDIR)/shared_clown.o $(OBJDIR)/shared_baroness.o $(OBJDIR)/shared_djimmi.o $(OBJDIR)/shared_grim.o $(OBJDIR)/shared_bee.o $(OBJDIR)/shared_wally.o $(OBJDIR)/shared_pirate.o $(OBJDIR)/shared_mouse.o $(OBJDIR)/shared_mermaid.o $(OBJDIR)/shared_robot.o $(OBJDIR)/shared_sally.o $(OBJDIR)/shared_train.o $(OBJDIR)/shared_circus.o $(OBJDIR)/shared_circus_actors.o $(OBJDIR)/shared_circus_fx.o $(OBJDIR)/shared_mountain.o $(OBJDIR)/shared_mountain_actors.o $(OBJDIR)/shared_mountain_fx.o $(OBJDIR)/shared_mountain_fx_actors.o: CXXFLAGS += -Os

# Los efectos sueltos y los sonidos del nivel: shared/circus_fx.cpp y shared/mountain_fx*.cpp no dibujan.
$(OBJDIR)/shared_circus_fx.o $(OBJDIR)/shared_mountain_fx.o $(OBJDIR)/shared_mountain_fx_actors.o: $(OBJDIR)/shared_%.o: $(PC)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/shared_%.o: $(PC)/render_%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

ifeq ($(LIVE)$(LIVE_ME),11)
$(OBJDIR)/mapper.o: $(LAB)/core/me-core-mapping.c
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/me-mist.o: $(LAB)/mist/me-mist.c
	$(CC) $(CFLAGS) -DPRX_FREE=1 -c $< -o $@
$(OBJDIR)/me-mist-%.o: $(LAB)/mist/me-mist-%.c
	$(CC) $(CFLAGS) -DPRX_FREE=1 -c $< -o $@
endif
.PHONY: shared
shared: $(SHARED) $(OBJDIR)/libcuphead_core_psp.a
-include $(patsubst %.o,%.d,$(filter %.o,$(OBJS)))
