#pragma once

#include "raylib.h"

namespace RenderUtils {
    inline void drawTextureInRect(Texture2D texture, Rectangle dest){
        if(texture.id == 0) return;

        Rectangle src{
            0.0f, 0.0f,
            static_cast<float>(texture.width),
            static_cast<float>(texture.height)
        };
        
        DrawTexturePro(texture, src, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }
}