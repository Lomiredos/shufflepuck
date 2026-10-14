#pragma once

struct cpu_font;
struct cpu_texture;

bool createTextureWithText(cpu_texture* pTexture, cpu_font* pFont, const char* text, int align = 0, void* pTint = nullptr);

bool drawTextInRect(cpu_texture* pTexture, cpu_font* pFont, const char* text, int rectX, int rectY, int rectW, int rectH, int align = 0, void* pTint = nullptr);
