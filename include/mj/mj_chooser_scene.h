#ifndef MJ_CHOOSER_SCENE_H
#define MJ_CHOOSER_SCENE_H

#include <bn_string.h>
#include <bn_vector.h>
#include <bn_sprite_ptr.h>

#include "mj_scene.h"

namespace mj
{

class core;

class chooser_scene final : public scene
{

public:
    explicit chooser_scene(core& core);

    [[nodiscard]] bn::optional<scene_type> update() final;

private:
    core& _core;
    int _cursor_idx;
    bool _game_chosen;
    int _game_chosen_index;
    int _difficulty_level_chosen;
    bn::sprite_ptr _cursor;
    bn::vector<bn::sprite_ptr, 16*64> _game_name_sprites;
    bn::vector<bn::string<16>, 64> _game_names;
    bn::vector<bn::sprite_ptr, 16> _game_difficulty_sprites;

    void update_cursor_position(bool _game_chosen);

    static constexpr int _CURSOR_OFFSET = -14;
    static constexpr int _X_START = -90;
    static constexpr int _Y_START = -70;
    static constexpr int _LINE_HEIGHT = 10;

    //0-8 -> easy, 9-17 -> medium, 18+ -> hard.
    static constexpr int _EASY_INITIAL_AMOUNT = 0;
    static constexpr int _MEDIUM_INITIAL_AMOUNT = 9;
    static constexpr int _HARD_INITIAL_AMOUNT = 18;

    //x_tab represents tabbed in x offset
    static constexpr int _x_tab = 30;
};

}

#endif