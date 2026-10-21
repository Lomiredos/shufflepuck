#include "pch.h"
#include "Scoreboard.h"
#include "TimeFormat.h"

static const int SCORE_MARGIN = 8;
static const int SCORE_HALF_W = 256;
static const int TEXTURE_W = 512;
static const int TEXTURE_H = 256;

// Bandes horizontales de la texture du score
static const int TIME_ROW_H = 96;
static const int NAME_ROW_Y = 96;
static const int NAME_ROW_H = 56;
static const int SCORE_ROW_Y = 152;

static const float PANEL_YAW = -1.5708f;
static const float FRAME_PADDING = 0.1f;

static void fillRect(cpu_texture* pTexture, int x, int y, int w, int h)
{
	int x1 = std::min(x + w, pTexture->width);
	int y1 = std::min(y + h, pTexture->height);
	for (int py = std::max(y, 0); py < y1; ++py)
	{
		for (int px = std::max(x, 0); px < x1; ++px)
		{
			byte* p = &pTexture->bgra[(py * pTexture->width + px) * 4];
			p[0] = 0;
			p[1] = 0;
			p[2] = 0;
			p[3] = 255;
		}
	}
}

void Scoreboard::initTexture(cpu_texture& _texture, int _width, int _height)
{
	_texture.Close();
	_texture.width = _width;
	_texture.height = _height;
	_texture.count = _width * _height;
	_texture.size = _texture.count * 4;
	_texture.bgra = new byte[_texture.size];
	fillRect(&_texture, 0, 0, _width, _height);
}

cpu_entity* Scoreboard::createPanel(cpu_mesh* _pCube, const XMFLOAT3& _pos, const XMFLOAT3& _scale, float _yaw, cpu_material* _pMaterial)
{
	cpu_entity* e = cpuEngine.CreateEntity();
	e->pMesh = _pCube;
	e->pMaterial = _pMaterial;
	e->transform.pos = _pos;
	e->transform.sca = _scale;
	if (_yaw != 0.f)
		e->transform.SetYPR(_yaw, 0.f, 0.f);
	return e;
}

void Scoreboard::create(cpu_mesh* _pCube)
{
	m_font.Create(64);

	initTexture(m_scoreTexture, TEXTURE_W, TEXTURE_H);
	initTexture(m_recordTexture, TEXTURE_W, TEXTURE_H);
	m_scoreMaterial.pTexture = &m_scoreTexture;
	m_recordMaterial.pTexture = &m_recordTexture;

	// Panneau du score, face a la table, avec son cadre blanc derriere
	XMFLOAT3 scorePos = { -24.f, 11.f, 35.f };
	XMFLOAT3 scoreScale = { 2.f, 4.5f, 5.5f };
	createPanel(_pCube, scorePos, scoreScale, PANEL_YAW, &m_scoreMaterial);
	createPanel(_pCube, { scorePos.x, scorePos.y, scorePos.z + FRAME_PADDING },
		{ scoreScale.x, scoreScale.y + FRAME_PADDING, scoreScale.z + FRAME_PADDING }, PANEL_YAW, nullptr);

	// Panneau des records, sur le mur de gauche
	XMFLOAT3 recordPos = { -35.f, 11.f, 28.f };
	XMFLOAT3 recordScale = { 1.f, 2.5f, 3.5f };
	createPanel(_pCube, recordPos, recordScale, 0.f, &m_recordMaterial);
	createPanel(_pCube, { recordPos.x - FRAME_PADDING, recordPos.y, recordPos.z },
		{ recordScale.x + FRAME_PADDING, recordScale.y + FRAME_PADDING, recordScale.z + FRAME_PADDING }, 0.f, nullptr);

	drawNames(m_recordTexture, "Win", "Loose", 40);
}

void Scoreboard::setTime(int _seconds)
{
	if (_seconds == m_displayedTime) return;
	m_displayedTime = _seconds;

	XMFLOAT3 white = { 1.f, 1.f, 1.f };
	fillRect(&m_scoreTexture, 0, 0, m_scoreTexture.width, TIME_ROW_H);
	drawTextInRect(&m_scoreTexture, &m_font, formatMinSec(_seconds).c_str(), SCORE_MARGIN, SCORE_MARGIN, m_scoreTexture.width - 2 * SCORE_MARGIN, TIME_ROW_H - SCORE_MARGIN, CPU_TEXT_CENTER, &white);
}

void Scoreboard::setNames(const std::string& _left, const std::string& _right)
{
	drawNames(m_scoreTexture, _left, _right, NAME_ROW_Y + 4);
}

void Scoreboard::drawNames(cpu_texture& _texture, const std::string& _left, const std::string& _right, int _y)
{
	XMFLOAT3 yellow = { 1.f, 1.f, 0.f };
	fillRect(&_texture, 0, _y - 4, _texture.width, NAME_ROW_H);
	drawTextInRect(&_texture, &m_font, _left.c_str(), SCORE_MARGIN, _y, SCORE_HALF_W - 2 * SCORE_MARGIN, 50, CPU_TEXT_CENTER, &yellow);
	drawTextInRect(&_texture, &m_font, _right.c_str(), SCORE_HALF_W + SCORE_MARGIN, _y, SCORE_HALF_W - 2 * SCORE_MARGIN, 50, CPU_TEXT_CENTER, &yellow);
}

void Scoreboard::setScore(int _left, int _right)
{
	XMFLOAT3 red = { 1.f, 0.f, 0.f };
	fillRect(&m_scoreTexture, 0, SCORE_ROW_Y, m_scoreTexture.width, m_scoreTexture.height - SCORE_ROW_Y);
	drawTextInRect(&m_scoreTexture, &m_font, std::to_string(_left).c_str(), SCORE_MARGIN, SCORE_ROW_Y, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
	drawTextInRect(&m_scoreTexture, &m_font, std::to_string(_right).c_str(), SCORE_HALF_W + SCORE_MARGIN, SCORE_ROW_Y, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
}

void Scoreboard::setRecords(int _winSeconds, int _loseSeconds)
{
	const int y = 100;
	XMFLOAT3 red = { 1.f, 0.f, 0.f };
	fillRect(&m_recordTexture, 0, y, m_recordTexture.width, m_recordTexture.height - y);
	drawTextInRect(&m_recordTexture, &m_font, formatMinSec(_winSeconds).c_str(), SCORE_MARGIN, y, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
	drawTextInRect(&m_recordTexture, &m_font, formatMinSec(_loseSeconds).c_str(), SCORE_HALF_W + SCORE_MARGIN, y, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
}
