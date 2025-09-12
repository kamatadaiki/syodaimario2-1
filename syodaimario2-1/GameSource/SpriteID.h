#pragma once

#define SPRITE_SHEET_COLS 32  // 横に32ブロック
#define SPRITE_ID(row, col) ((row) * SPRITE_SHEET_COLS + (col))

// ==== アイテム ====
enum ItemSprite {
    ITEM_COIN = SPRITE_ID(1, 0),   // コイン
    ITEM_MUSH = SPRITE_ID(0, 1),   // キノコ
    ITEM_STAR = SPRITE_ID(0, 7),   // スター
};

// ==== ブロック ====
enum BlockSprite {
    BLOCK_QUESTION = SPRITE_ID(2, 0), // ハテナブロック
    BLOCK_BRICK = SPRITE_ID(2, 6), // レンガ
    BLOCK_EMPTY = SPRITE_ID(2, 8), // 空ブロック
    BLOCK_SOLID = SPRITE_ID(2, 4), // 固定ブロック
    BLOCK_LIFT = SPRITE_ID(2, 7), // 固定ブロック
};

// ==== 土管 ====
enum PipeSprite {
    // 縦土管
    PIPE_TOP_LEFT = SPRITE_ID(1, 10),
    PIPE_TOP_RIGHT = SPRITE_ID(1, 11),
    PIPE_BODY_LEFT = SPRITE_ID(2, 10),
    PIPE_BODY_RIGHT = SPRITE_ID(2, 11),

    // 横土管
    PIPE_LEFT_TOP = SPRITE_ID(1, 12),
    PIPE_LEFT_BOTTOM = SPRITE_ID(2, 12),
    PIPE_BODY_TOP = SPRITE_ID(1, 13),
    PIPE_BODY_BOTTOM = SPRITE_ID(2, 13),
};

// ==== マリオ ====
enum PlayerSprite {
    // ちびマリオ
    PLAYER_SMALL_IDLE = SPRITE_ID(7, 0),
    PLAYER_SMALL_WALK1 = SPRITE_ID(7, 1),
    PLAYER_SMALL_WALK2 = SPRITE_ID(7, 2),
    PLAYER_SMALL_WALK3 = SPRITE_ID(7, 3),
    PLAYER_SMALL_BRAKE = SPRITE_ID(7, 4),
    PLAYER_SMALL_JUMP = SPRITE_ID(7, 5),
    PLAYER_SMALL_DEAD = SPRITE_ID(7, 6),
    PLAYER_SMALL_SQUAT = SPRITE_ID(7, 6),
    // スター
    PLAYER_STAR_IDLE = SPRITE_ID(13, 0),
    PLAYER_STAR_WALK1 = SPRITE_ID(13, 1),
    PLAYER_STAR_WALK2 = SPRITE_ID(13, 2),
    PLAYER_STAR_WALK3 = SPRITE_ID(13, 3),
    PLAYER_STAR_BRAKE = SPRITE_ID(13, 4),
    PLAYER_STAR_JUMP = SPRITE_ID(13, 5),
    PLAYER_STAR_SQUAT = SPRITE_ID(13, 6),
};

// ==== ノコノコ ====
enum EnemySprite {
    ENEMY_KOOPA_WALK1 = SPRITE_ID(3, 0),
    ENEMY_KOOPA_WALK2 = SPRITE_ID(3, 1),
    ENEMY_KOOPA_SHELL = SPRITE_ID(4, 4),

    ENEMY_GOOMBA_WALK1 = SPRITE_ID(5, 7),
    ENEMY_GOOMBA_WALK2 = SPRITE_ID(5, 8),
    ENEMY_GOOMBA_FLAT = SPRITE_ID(5, 9),
};
