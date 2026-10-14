#include "pch.h"
#include "TextTexture.h"

bool createTextureWithText(cpu_texture* pTexture, cpu_font* pFont, cstr text, int align, void* pTint)
{
	if (pTexture == nullptr || pFont == nullptr || text == nullptr || pFont->bgra.empty())
		return false;

	std::vector<std::string> lines;
	std::string current;
	for (cstr c = text; *c; ++c)
	{
		if (*c == '\n')
		{
			lines.push_back(current);
			current.clear();
		}
		else
			current += *c;
	}
	lines.push_back(current);

	size_t maxLen = 0;
	for (const std::string& line : lines)
		maxLen = std::max(maxLen, line.size());

	int width = (int)maxLen * pFont->advance;
	int height = (int)lines.size() * pFont->cellH;
	if (width <= 0 || height <= 0)
		return false;

	int texW = 1;
	while (texW < width) texW <<= 1;
	int texH = 1;
	while (texH < height) texH <<= 1;

	int offsetX = (texW - width) / 2;
	int offsetY = (texH - height) / 2;

	pTexture->Close();
	pTexture->width = texW;
	pTexture->height = texH;
	pTexture->count = texW * texH;
	pTexture->size = pTexture->count * 4;
	pTexture->bgra = new byte[pTexture->size];
	memset(pTexture->bgra, 0, pTexture->size);

	for (int l = 0; l < (int)lines.size(); ++l)
	{
		const std::string& line = lines[l];
		int lineW = (int)line.size() * pFont->advance;

		int x = offsetX;
		if (align == CPU_TEXT_CENTER)
			x += (width - lineW) / 2;
		else if (align == CPU_TEXT_RIGHT)
			x += width - lineW;
		int y = offsetY + l * pFont->cellH;

		for (char c : line)
		{
			cpu_glyph& g = pFont->glyph[(byte)c];
			if (g.valid)
				cpu_img32::AlphaBlend(pFont->bgra.data(), pFont->width, pFont->height, pTexture->bgra, texW, texH, g.x + std::max(0, (g.w - pFont->advance) / 2), g.y, x, y, std::min(g.w, pFont->advance), g.h, (XMFLOAT3*)(pTint));
			x += pFont->advance;
		}
	}

	return true;
}

bool drawTextInRect(cpu_texture* pTexture, cpu_font* pFont, cstr text, int rectX, int rectY, int rectW, int rectH, int align, void* pTint)
{
	if (pTexture == nullptr || pTexture->bgra == nullptr || pFont == nullptr || text == nullptr || pFont->bgra.empty())
		return false;

	std::vector<std::string> lines;
	std::string current;
	for (cstr c = text; *c; ++c)
	{
		if (*c == '\n')
		{
			lines.push_back(current);
			current.clear();
		}
		else
			current += *c;
	}
	lines.push_back(current);

	size_t maxLen = 0;
	for (const std::string& line : lines)
		maxLen = std::max(maxLen, line.size());

	int textW = (int)maxLen * pFont->advance;
	int textH = (int)lines.size() * pFont->cellH;
	if (textW <= 0 || textH <= 0 || rectW <= 0 || rectH <= 0)
		return false;

	float scale = std::min((float)rectW / textW, (float)rectH / textH);
	int outW = (int)(textW * scale);
	int outH = (int)(textH * scale);

	int originX = rectX;
	if (align == CPU_TEXT_CENTER)
		originX += (rectW - outW) / 2;
	else if (align == CPU_TEXT_RIGHT)
		originX += rectW - outW;
	int originY = rectY + (rectH - outH) / 2;

	int x0 = std::max({ originX, rectX, 0 });
	int y0 = std::max({ originY, rectY, 0 });
	int x1 = std::min({ originX + outW, rectX + rectW, pTexture->width });
	int y1 = std::min({ originY + outH, rectY + rectH, pTexture->height });

	XMFLOAT3 tint = pTint ? *(XMFLOAT3*)pTint : XMFLOAT3(1.f, 1.f, 1.f);
	float invScale = 1.f / scale;

	for (int py = y0; py < y1; ++py)
	{
		int ty = (int)((py - originY + 0.5f) * invScale);
		int l = ty / pFont->cellH;
		if (l < 0 || l >= (int)lines.size())
			continue;
		const std::string& line = lines[l];
		int gy = ty - l * pFont->cellH;

		int lineW = (int)line.size() * pFont->advance;
		int lineX = 0;
		if (align == CPU_TEXT_CENTER)
			lineX = (textW - lineW) / 2;
		else if (align == CPU_TEXT_RIGHT)
			lineX = textW - lineW;

		for (int px = x0; px < x1; ++px)
		{
			int tx = (int)((px - originX + 0.5f) * invScale) - lineX;
			if (tx < 0 || tx >= lineW)
				continue;
			int charIndex = tx / pFont->advance;
			cpu_glyph& g = pFont->glyph[(byte)line[charIndex]];
			int gx = tx - charIndex * pFont->advance + std::max(0, (g.w - pFont->advance) / 2);
			if (!g.valid || gx < 0 || gx >= g.w || gy >= g.h)
				continue;

			const byte* src = &pFont->bgra[((g.y + gy) * pFont->width + (g.x + gx)) * 4];
			byte a = src[3];
			if (a == 0)
				continue;

			byte* dst = &pTexture->bgra[(py * pTexture->width + px) * 4];
			float inv = 1.f - a / 255.f;
			dst[0] = (byte)std::min(255.f, src[0] * tint.z + dst[0] * inv);
			dst[1] = (byte)std::min(255.f, src[1] * tint.y + dst[1] * inv);
			dst[2] = (byte)std::min(255.f, src[2] * tint.x + dst[2] * inv);
			dst[3] = (byte)std::min(255.f, a + dst[3] * inv);
		}
	}

	return true;
}
