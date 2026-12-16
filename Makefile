##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile
##

SRC = source/engine/engine_basics.c                            	\
	source/engine/engine_events.c                          		\
	source/engine/engine_get.c                             		\
	source/engine/event_tab.c                              		\
	source/event_func/event_func_move_player.c             		\
	source/event_func/event_func_player_handling.c         		\
	source/event_func/event_func_window_handling.c         		\
	source/garbage_collector/garbage_collector_basics.c    		\
	source/image/image_basics.c                            		\
	source/image/image_change.c                            		\
	source/image/image_check.c                             		\
	source/image/image_get.c                               		\
	source/image_func/image_func_pause.c                   		\
	source/image_func/image_func_settings.c                		\
	source/image_func/image_func_start_saves.c             		\
	source/image_func/image_func_switch_scenes.c           		\
	source/linked_list/linked_list_basics.c                		\
	source/linked_list/linked_list_get.c                   		\
	source/linked_list/linked_list_handling.c              		\
	source/map/tabs/floor_tab.c                                 \
	source/map/tabs/map_tab.c                                 	\
	source/map/tabs/object_tab.c                                \
	source/map/tabs/tp_tab.c                                	\
	source/map/map_basics.c                                		\
	source/map/map_check.c                             			\
	source/map/map_draw.c                                  		\
	source/map/map_get.c                                  		\
	source/map/map_load.c                                  		\
	source/map/map_mini_map.c									\
	source/map/map_update.c                                		\
	source/maths/maths_basics.c                            		\
	source/music/music_basics.c                            		\
	source/player/player_basics.c                          		\
	source/player/player_get.c                             		\
	source/player/player_handle.c                          		\
	source/player/player_save.c                            		\
	source/player/player_skin.c                            		\
	source/player/player_stats.c                           		\
	source/player/player_update.c                          		\
	source/player/player_update_frame.c                    		\
	source/player/skin_tab.c                               		\
	source/player/stat_tab.c                               		\
	source/player/state_tab.c                              		\
	source/save/save_get.c                                 		\
	source/save/save_load.c                                		\
	source/save/save_tab.c                                 		\
	source/save/save_type.c                                		\
	source/save/save_type_load.c                           		\
	source/save/save_write.c                               		\
	source/scene/tabs/image_tab.c                               \
	source/scene/tabs/music_tab.c                             	\
	source/scene/tabs/scene_tab.c                          		\
	source/scene/tabs/sound_tab.c                               \
	source/scene/tabs/text_tab.c                                \
	source/scene/scene_basics.c                            		\
	source/scene/scene_drag.c                              		\
	source/scene/scene_game.c                              		\
	source/scene/scene_get.c                               		\
	source/scene/scene_handle.c                            		\
	source/scene/scene_manage.c                            		\
	source/scene/scene_save.c                              		\
	source/scene/scene_update.c                            		\
	source/scene_manager/scene_manager_basics.c            		\
	source/scene_manager/scene_manager_get.c               		\
	source/scene_manager/scene_manager_manage.c            		\
	source/sound/sound_basics.c                            		\
	source/text/text_basics.c                              		\
	source/text/text_check.c                               		\

OBJ = $(SRC:.c=.o)

MAIN = main.c

MAIN_OBJ = $(MAIN:.c=.o)


NAME =	my_rpg

CC := $(shell command -v epiclang || echo cc)

BREW_PREFIX := $(shell brew --prefix 2>/dev/null || echo /opt/homebrew)

ifneq ($(wildcard .deps/lib),)
    DEPS_INCLUDES = -isystem .deps/include
    DEPS_LIBS = -L.deps/lib -Wl,-rpath,@loader_path/.deps/lib \
		-Wl,-rpath,@loader_path/.deps/Frameworks
else
    DEPS_INCLUDES = -I$(BREW_PREFIX)/include
    DEPS_LIBS = -L$(BREW_PREFIX)/lib
endif

CSFML_LIB = $(DEPS_LIBS) -l csfml-window -l csfml-audio -l csfml-graphics -l csfml-system -lm

INCLUDES = -I./include -I./source $(DEPS_INCLUDES)

CFLAGS = $(INCLUDES) -Wall -Wextra


TEST_SRC = tests/unit_tests/tests_engine/*.c \
	tests/unit_tests/tests_event_func/*.c \
	tests/unit_tests/tests_garbage_collector/*.c \
	tests/unit_tests/tests_image/*.c \
	tests/unit_tests/tests_image_func/*.c \
	tests/unit_tests/tests_linked_list/*.c \
	tests/unit_tests/tests_map/*.c \
	tests/unit_tests/tests_maths/*.c \
	tests/unit_tests/tests_music/*.c \
	tests/unit_tests/tests_player/*.c	\
	tests/unit_tests/tests_save/*.c \
	tests/unit_tests/tests_scene/*.c \
	tests/unit_tests/tests_scene_manager/*.c \
	tests/unit_tests/tests_sound/*.c \
	tests/unit_tests/tests_text/*.c \

TEST_NAME = tests_exec

TEST_CC = gcc


all: $(NAME)

$(NAME): $(MAIN_OBJ) $(OBJ)
	$(CC) -o $(NAME) $(MAIN_OBJ) $(OBJ) $(CSFML_LIB)

clean:
	rm -f $(OBJ)
	rm -f $(MAIN_OBJ)
	rm -f *.gcno
	rm -f *.gcda
	rm -f *.gcov
	rm -f valgrind-out.txt
	rm -f $(TEST_NAME)

fclean:	clean
	rm -f $(NAME)

re:
	$(MAKE) fclean
	$(MAKE) all

tests_run:
	rm -f *.gcno
	rm -f *.gcda
	$(TEST_CC) -o $(TEST_NAME) --coverage \
	$(TEST_SRC) $(SRC) $(INCLUDES) $(CSFML_LIB) -lcriterion
	./$(TEST_NAME)

gcovrex:
	$(MAKE) tests_run
	gcovr --gcov-executable "llvm-cov gcov" \
		--exclude "tests/.*"
	gcovr --txt-metric branch --gcov-executable "llvm-cov gcov" \
		--exclude "tests/.*"
	$(MAKE) fclean

compile: $(NAME)
	./$(NAME)

.PHONY: all clean fclean re compile tests_run gcovrex
