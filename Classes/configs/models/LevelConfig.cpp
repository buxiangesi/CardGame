#include "LevelConfig.h"

LevelConfig::LevelConfig()
{
}

LevelConfig::~LevelConfig()
{
}

void LevelConfig::addPlayfieldCard(const CardConfigData& card)
{
    _playfieldCards.push_back(card);
}

void LevelConfig::addStackCard(const CardConfigData& card)
{
    _stackCards.push_back(card);
}

void LevelConfig::clear()
{
    _playfieldCards.clear();
    _stackCards.clear();
}
