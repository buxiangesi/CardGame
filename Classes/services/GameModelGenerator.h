#ifndef __GAME_MODEL_GENERATOR_H__
#define __GAME_MODEL_GENERATOR_H__

#include "models/GameModel.h"
#include "configs/models/LevelConfig.h"
#include "views/GameView.h"

/**
 * @brief 游戏模型生成服务
 * 职责：将静态配置（LevelConfig）转换为动态运行时数据（GameModel）
 *
 * 特点：
 * - 无状态服务，使用静态方法
 * - 不持有数据，通过参数接收和返回数据
 * - 负责将配置数据转换为运行时游戏数据
 */
class GameModelGenerator
{
public:
    /**
     * @brief 从关卡配置生成游戏模型
     * @param levelConfig 关卡静态配置
     * @param gameModel 输出的游戏模型（引用传参修改原始数据）
     *
     * 逻辑：
     * 1. 清空gameModel的现有数据
     * 2. 将levelConfig中的Playfield卡牌转换为运行时CardModel
     * 3. 将levelConfig中的Stack卡牌转换为运行时CardModel
     * 4. 自动生成卡牌ID（从1开始递增）
     */
    static void generateFromLevelConfig(const LevelConfig* levelConfig, GameModel* gameModel);

private:
    // 禁止实例化（纯静态服务类）
    GameModelGenerator() = delete;
    ~GameModelGenerator() = delete;
};

#endif // __GAME_MODEL_GENERATOR_H__
