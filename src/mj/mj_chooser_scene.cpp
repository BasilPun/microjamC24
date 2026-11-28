#include "mj_chooser_scene.h"
#include "mj_scene_type.h"

#include "mj_core.h"
#include "mj_game_list.h"
#include "mj_game.h"

#include <bn_unique_ptr.h>
#include <bn_backdrop.h>
#include <bn_color.h>
#include <bn_keypad.h>
#include <bn_fixed_point.h>
// Tutor debug
#include "bn_sprite_items_mj_small_astro.h"

namespace mj {

chooser_scene::chooser_scene(core& core) :
    _core(core),
    _cursor_idx(_core.sram_data().chosen_game()),
    _game_chosen(false),
    _cursor(bn::sprite_items::mj_small_astro.create_sprite(12)) {
        bn::backdrop::set_color(bn::color(0, 0, 0));

        auto& text_generator = core.small_text_generator();

        game_data fake_game_data = {
            core.text_generator(),
            core.small_text_generator(),
            core.big_text_generator(),
            core.random(),
            300,
            true // Do not play any music/sounds from the game constructors on the menu screen
        };
        int y = _Y_START;
        text_generator.generate({_X_START, y}, "All Games", _game_name_sprites);
        y += _LINE_HEIGHT;

        bn::unique_ptr<mj::game> game;
        bn::span<game_list::function_type> game_list_entries = game_list::get();

        // If we have an old save file and games have been removed so our saved idx is invalid,
        // default to all games
        if(_cursor_idx >= game_list_entries.size()) {
            _cursor_idx = -1;
        }

        update_cursor_position(_game_chosen);

        for(int i = 0; i < game_list_entries.size(); i++) {
            game_list::function_type game_list_entry = game_list_entries[i];
            game.reset(game_list_entry(0, fake_game_data));
            auto title = game->title();
            _game_names.push_back(title);
            text_generator.generate({_X_START, y}, title, _game_name_sprites);
            y += _LINE_HEIGHT;
        }
        game.reset();
    }

[[nodiscard]] bn::optional<scene_type> chooser_scene::update() {
    bn::optional<scene_type> next_scene = {};

    if(bn::keypad::down_pressed() && !_game_chosen) {
        _cursor_idx += 1;
        if(_cursor_idx >= _game_names.size()) {
            _cursor_idx = -1;
        }
    }
    if(bn::keypad::up_pressed() && !_game_chosen) {
        _cursor_idx -= 1;
        if(_cursor_idx < -1) {
            _cursor_idx = _game_names.size() - 1;
        }
    }

    if(bn::keypad::down_pressed() && _game_chosen) {
        _cursor_idx += 1;
        // Stay between chosen game's difficulties. Easy, medium, hard.
        if(_cursor_idx > (_game_chosen_index+3)) {
            _cursor_idx = (_game_chosen_index+1);
        }
    }

    if(bn::keypad::up_pressed() && _game_chosen) {
        _cursor_idx -= 1;
        if(_cursor_idx < (_game_chosen_index+1)) {
            _cursor_idx = (_game_chosen_index+3);
        }
    }

    if(bn::keypad::a_pressed() && !_game_chosen) {
        _game_chosen = true;
        // Make space for text
        auto& text_generator = _core.small_text_generator();
        bn::fixed current_y_height = _cursor.y();
        for(bn::sprite_ptr& sprite : _game_name_sprites) {
            if(current_y_height < sprite.y()) {
                sprite.set_y(sprite.y() + _LINE_HEIGHT * 3);
            }
        }
        _game_chosen_index = _cursor_idx;

        // Spawn difficulty text
        current_y_height += _LINE_HEIGHT;
        text_generator.generate({_X_START + _x_tab, current_y_height}, "Easy", _game_difficulty_sprites);
        current_y_height += _LINE_HEIGHT;
        text_generator.generate({_X_START + _x_tab, current_y_height}, "Medium", _game_difficulty_sprites);
        current_y_height += _LINE_HEIGHT;
        text_generator.generate({_X_START + _x_tab, current_y_height}, "Hard", _game_difficulty_sprites);

        // Tab into the difficulties
        _cursor_idx++;
    }
    else if(bn::keypad::a_pressed() && _game_chosen) {
        int difficulty_level_chosen = _cursor_idx - _game_chosen_index;
        int initial_amount_of_games;
        if (difficulty_level_chosen == 1){
            initial_amount_of_games = _EASY_INITIAL_AMOUNT;
        }
        else if(difficulty_level_chosen == 2){
            initial_amount_of_games = _MEDIUM_INITIAL_AMOUNT;
        }
        else{
            initial_amount_of_games = _HARD_INITIAL_AMOUNT;
        }
        auto& sram_data = _core.sram_data();
        sram_data.set_chosen_game(_game_chosen_index);
        sram_data.write();
        _core.set_chosen_game(_game_chosen_index);
        _core.set_amount_of_games(initial_amount_of_games);
        next_scene.emplace(mj::scene_type::GAME);
    }

    if(bn::keypad::b_pressed() && !_game_chosen) {
        next_scene.emplace(mj::scene_type::TITLE);
    }
    else if(bn::keypad::b_pressed() && _game_chosen) {
        // Getting back from locked difficulty selecrtion
        _cursor_idx = _game_chosen_index;
        _game_chosen = false;
        update_cursor_position(_game_chosen);

        // Undo creation og difficulty sprites.
        _game_difficulty_sprites.clear();
        bn::fixed current_y_height = _cursor.y();
        for(bn::sprite_ptr& sprite : _game_name_sprites) {
            if(current_y_height < sprite.y()) {
                sprite.set_y(sprite.y() - _LINE_HEIGHT * 3);
            }
        }
    }

    update_cursor_position(_game_chosen);

    return next_scene;
}

void chooser_scene::update_cursor_position(bool game_chosen) {
    if (!game_chosen){
        _cursor.set_x(_X_START + _CURSOR_OFFSET);
        _cursor.set_y(_Y_START + ((_cursor_idx + 1) * _LINE_HEIGHT));
    }
    else{
        _cursor.set_x(_X_START + _CURSOR_OFFSET + _x_tab);
        _cursor.set_y(_Y_START + ((_cursor_idx + 1) * _LINE_HEIGHT));
    }
}

}