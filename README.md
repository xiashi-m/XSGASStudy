# XSGASStudy

基于 **Unreal Engine 5** 与 **Gameplay Ability System（GAS）** 构建的第三人称动作 RPG 学习型工程。项目以 C++ 实现核心战斗框架，覆盖了 GAS 的网络复制、属性系统、技能系统、伤害计算、减益（Debuff）、升级成长、技能槽装备、UI 数据绑定与敌人 AI, 等完整链路。

---

视频讲解：[FlowUs 息流｜一站式知识创作与发布平台](https://flowus.cn/13027ea8-bb04-4285-8003-9c8e80dcda9d)

---

## 目录

- [技术栈与依赖](#技术栈与依赖)
- [整体架构](#整体架构)
- [目录结构](#目录结构)
- [核心系统详解](#核心系统详解)
  - [属性系统（AttributeSet）](#1-属性系统attributeset)
  - [GameplayTag 标签体系](#2-gameplaytag-标签体系)
  - [能力系统组件（ASC）](#3-能力系统组件asc)
  - [技能体系（Abilities）](#4-技能体系abilities)
  - [伤害计算管线](#5-伤害计算管线)
  - [数据驱动配置（DataAsset）](#6-数据驱动配置dataasset)
  - [角色与 AI](#7-角色与-ai)
  - [输入系统](#8-输入系统)
  - [UI 架构（Widget Controller）](#9-ui-架构widget-controller)
  - [函数库与全局单例](#10-函数库与全局单例)
  - [蓝图侧系统（含纯蓝图实现）](#11-蓝图侧系统含无独立-c-类的纯蓝图实现)
- [典型数据流](#典型数据流)
- [命名与约定](#命名与约定)

---

## 技术栈与依赖

- **引擎**：Unreal Engine 5
- **语言**：C++（主）+ 蓝图（扩展/配置）
- **模块依赖**（见 [`XSGASStudy.Build.cs`](XSGASStudy/XSGASStudy.Build.cs)）：

| 类别      | 模块                                                                                                                                   |
| ------- | ------------------------------------------------------------------------------------------------------------------------------------ |
| Public  | `Core`、`CoreUObject`、`Engine`、`InputCore`、`EnhancedInput`、`GameplayTags`、`GameplayTasks`、`AIModule`、`NavigationSystem`、`Slate`、`UMG` |
| Private | `GameplayAbilities`、`Niagara`                                                                                                        |

---

## 整体架构

GAS 的核心载体（ASC + AttributeSet）的归属遵循标准做法：

- **玩家角色**：ASC 与 AttributeSet 由 [`AXSPlayerState`](XSGASStudy/Player/XSPlayerState.h) 持有（支持死亡后属性保留与多人复制）。
- **敌人角色**：ASC 与 AttributeSet 由 [`AXSEnemy`](XSGASStudy/Character/XSEnemy.h) 自身持有。
- 二者统一继承自 [`AXSCharacterBase`](XSGASStudy/Character/Core/XSCharacterBase.h)，并实现 `IAbilitySystemInterface` 与 `ICombatInterface`。

UI 采用 **MVC 风格的 WidgetController 模式**：C++ 负责监听属性/标签变化并通过动态多播委托广播，UMG 蓝图只负责呈现。

> 📐 完整的分层关系图、类继承图、伤害结算时序图、网络复制图、行为树与 GameplayCue 表现链等，见 **[ARCHITECTURE.md](ARCHITECTURE.md)**。

---

## 目录结构

```
XSGASStudy/
├── XSGASStudy.Build.cs            模块依赖定义
├── XSGASStudy.h / .cpp            模块入口
├── XSGameplayTags.h / .cpp        原生 GameplayTag 单例
├── XSGASFunctionLibrary.h / .cpp  全局蓝图函数库
├── XSAssetManager.h / .cpp        自定义 AssetManager（启动时初始化原生标签）
│
├── ASC/                          能力系统核心
│   ├── Core/                     XSAbilitySystemComponent、XSAttributeSet
│   ├── Abilities/                技能实现
│   │   ├── Core/                 XSGameplayAbility（基类）、XSDamageGameplayAbility
│   │   ├── XSProjectileSpellAbility   投射物法术
│   │   ├── XSFireBoltAbility          火球术
│   │   └── XSBeamSpell                光束/链式法术
│   ├── ExecCalc/                 ExecCalc_Damage 伤害执行计算
│   ├── ModMagCalc/               MMC_MaxHealth、MMC_MaxMana 派生属性计算
│   ├── Data/                     AbilityInfo、LevelUpInfo、XSAttributesInfo、XSCharacterClassInfo
│   ├── Tasks/                    AbilityTask_TargetDataUnderMouse、AbilityTask_RotateToTargetData
│   ├── AsyncTasks/               AsyncAction_WaitCooldownChange（冷却监听）
│   ├── Debuff/                   DebuffNiagaraComponent
│   ├── XSAbilitySystemGlobals    自定义 GE Context 全局类
│   └── ...
│
├── Character/
│   ├── Core/XSCharacterBase      角色基类（GAS 宿主 + CombatInterface）
│   ├── XSCharacter               玩家角色
│   └── XSEnemy                    敌人角色（含血条、AI、高亮）
│
├── Player/
│   ├── XSPlayerController        点击移动、光标追踪、技能输入、伤害飘字
│   └── XSPlayerState             玩家 ASC/属性宿主、XP/等级
│
├── AI/XSAIController             行为树驱动的敌人 AI
├── Input/                        XSInputConfig、XSEnhancedInputComponent（标签化输入）
├── Interface/                    CombatInterface、EnemyInterface、PlayerInterface
├── Actor/                        XSProjectileActor、XSEffectActor
├── Game/XSGameModeBase
├── Types/                        XSGASTypes（FDamageEffectParams 等）、XSEffectMessages
├── Log/XSGASLog                  自定义日志分类
└── UI/
    ├── HUD/XSHUD                 创建并缓存各 WidgetController
    ├── Controller/              OverlayWidgetController、AttributeMenuWidgetController、
    │                            SkillMenuWidgetController（+ Core/XSWidgetController 基类）
    └── Widget/                  XSUserWidget、DamageTextComponent（伤害飘字）
```

`Content/Blueprint/` 下的资产（与上述 C++ 类配套）：

```
Content/Blueprint/
├── ASC/
│   ├── Data/                   CurveTable: CT_Cost / CT_Damage /
│   │                           CT_DamageCalculationCoefficients / CT_XP_Reward
│   │                           DataAsset: DA_AttributeInfos / DA_XSCharacterClassinfos /
│   │                           DA_XSEffectMessageInfos
│   ├── Player/Ability/         GA_FireBoltAbility、GA_Electrocute（链式闪电）、
│   │                           GA_HitReact、GA_ListenForEvent（事件驱动被动）
│   │                           + 各自 GE_Cost_* / GE_Cooldown_*
│   ├── Player/Effect/          GE_Damage、GE_XSPrimary/Secondary/VitalAttributes、
│   │                           GE_HitReact、GE_EventBasedEffect
│   ├── Enemy/                  GA_XSMeleeAttack、GE_Enemy*Attributes、GE_EnemyDamage
│   └── GameplayCueNotifies/    GC_ShockBurst / GC_ShockLoop / GC_ShockLoop2（电击特效）
│
├── AI/                         BP_XSAIController、BT_EnemyBehaviorTree、BB_EnemyBlackboard
│   ├── Service/                BTS_FindNearestPlayer（寻找最近玩家）
│   └── Task/                   BTT_Task_Attack、BTT_Task_GoAroundTarget（绕后走位）
│
├── Character/
│   ├── XSCharacter/            BP_XSCharacter、ABP_XSCharacterAnim
│   └── Enemy/                  BP_EnemyBase、BP_EnemyTurtleShell（+ Anim/Outline 材质）
│
├── Actor/
│   ├── Effect/                 BP_XSEffectActor、Health/Mana Potion、Fire（BP_Fire + GE_Fire）
│   └── Fade/                   BP_FadeActor、BI_FadeInterface、M_WorldGridMaterial_Fade、
│                               SM_FadeBox（相机遮挡淡出系统，纯蓝图）
│
├── AnimNotifies/              AN_MontageEvent（蒙太奇发 GameplayEvent）
├── Input/                     IMC_XSContext、IA_1..8 / LMB / RMB / Move / Shift /
│                              SpringArmLength、DA_XSInputConfig
├── GameMode / Player / Interface
└── UI/
    ├── Controller/            BP_Overlay/AttributeMenu/SkillMenuWidgetController
    ├── Data/                  DA_AbilityInfos、DA_LevelInfo、DT_RichTextStyle
    ├── HUD/                   BP_XSHUD
    └── Widget/                Overlay（WBP_GlassBallRed/Blue 球形血蓝球、技能槽、经验、
                               LevelUpMessage）、AttributeMenu、SillMenu（技能菜单）、
                               Nameplates（敌我血条铭牌）、FloatingText（伤害飘字）、
                               EffectMessage、Button、Titlebar
```

---

## 核心系统详解

### 1. 属性系统（AttributeSet）

文件：[`XSAttributeSet.h`](XSGASStudy/ASC/Core/XSAttributeSet.h) / `.cpp`

使用 `ATTRIBUTE_ACCESSORS` 宏批量生成属性的 Getter/Setter/Initter，并全部以 `ReplicatedUsing = OnRep_xxx` 复制。属性分四类：

| 分类                 | 属性                                                                                                                      |
| ------------------ | ----------------------------------------------------------------------------------------------------------------------- |
| **主属性 Primary**    | 力量 Strength、智力 Intelligence、韧性 Resilience、精力 Vigor                                                                      |
| **次级属性 Secondary** | 护甲 Armor、护甲穿透 ArmorPenetration、格挡几率 BlockChance、暴击几率/伤害/抗性 CriticalHit、生命/法力回复 Regeneration、最大生命 MaxHealth、最大法力 MaxMana |
| **关键属性 Vital**     | 当前生命 Health、当前法力 Mana                                                                                                   |
| **抗性 Resistance**  | 火 Fire、雷 Lightning、物理 Physical                                                                                          |
| **元属性 Meta**       | IncomingDamage（入站伤害）、IncomingXP（入站经验）、AttributePoints（属性点）                                                              |

关键逻辑：

- `PreAttributeChange` — 对 Health/Mana 做 0~Max 的边界钳制。
- `PostGameplayEffectExecute` — 通过 `SetEffectProperties` 收集 Source/Target 的 ASC、Avatar、Controller、Character 至 `FEffectProperties`，再分发到：
  - `HandleIncomingDamage` — 结算入站伤害、扣血、判定死亡、触发 HitReact、广播伤害飘字、触发 Debuff、发送 XP 事件。
  - `HandleIncomingXP` — 处理入站经验、升级、属性点/技能点奖励。
- **Meta 属性**（IncomingDamage / IncomingXP）作为"临时管道"，不复制，结算后清零。

### 2. GameplayTag 标签体系

文件：[`XSGameplayTags.h`](XSGASStudy/XSGameplayTags.h) / `.cpp`

单例 `FXSGameplayTags`，通过 `InitializeNativeGameplayTags()` 在启动时注册全部原生标签（由 [`XSAssetManager`](XSGASStudy/XSAssetManager.h) 触发）。涵盖：

- **属性标签**：`Attributes.Primary.*` / `Secondary.*` / `Vital.*` / `Resistance.*`
- **输入标签**：`InputTag.LMB/RMB/1..8/Passive_1/Passive_2`
- **蒙太奇标签**：`Montage.Attack.*`
- **伤害类型**：`Damage`、`Damage.Fire/Lightning/Arcane/Physical`
- **技能/状态**：`Abilities.Status.{Locked/Eligible/Unlocked/Equipped}`、`Abilities.Type.{Offensive/Passive/None}`、`Abilities.Fire.FireBolt`、`Abilities.Lightning.Electrocute` 等
- **冷却**：`Cooldown.Fire.FireBolt` 等
- **减益**：`Debuff.{Burn/Stun/Arcane/Physical}` 与 `Debuff.{Chance/Damage/Duration/Frequency}`
- **玩家阻断**：`Player.Block.*`（阻断输入/光标追踪等）

两个重要映射表：

- `DamageTypesToResistances` — 伤害类型 → 对应抗性属性。
- `DamageTypesToDebuffs` — 伤害类型 → 对应减益。

### 3. 能力系统组件（ASC）

文件：[`XSAbilitySystemComponent.h`](XSGASStudy/ASC/Core/XSAbilitySystemComponent.h) / `.cpp`

在标准 `UAbilitySystemComponent` 上扩展了完整的"技能管理 + 输入分发 + 技能槽装备"能力：

- **输入分发**：`AbilityInputTagPressed/Held/Released`，按 `InputTag` 激活对应技能。
- **技能授予**：`AddCharacterAbilities`、`AddAndActivateCharacterPassiveAbilities`。
- **状态机**：`UpdateAbilityStatuses` 按等级解锁技能（Locked → Eligible → Unlocked → Equipped）。
- **属性/技能点消费**：`ServerUpgradeAttribute`、`ServerSpendSkillPoint`（Server RPC）。
- **技能槽装备**：`ServerEquipAbility` / `ClientEquipAbility`，配合 `AssignSlotToAbility`、`ClearAbilitiesOfSlot`、`SlotIsEmpty`、`GetSpecWithSlot` 等一套槽位管理函数。
- **委托**：`OnEffectAssetTagsDelegate`、`AbilitiesGivenDelegate`、`AbilityStatusChanged`、`AbilityEquipped` 供 UI 订阅。
- 静态工具：从 `FGameplayAbilitySpec` 提取 InputTag / AbilityTag / Status / Slot。

### 4. 技能体系（Abilities）

- [`XSGameplayAbility`](XSGASStudy/ASC/Abilities/Core/XSGameplayAbility.h) — 基类。携带 `StartupInputTag`，提供 `GetDescription` / `GetNextLevelDescription` / `GetLockedDescription`（UI 技能描述）、`GetManaCost` / `GetCooldown`（从 GE 的 Modifier 反查耗蓝与冷却）。
- `XSDamageGameplayAbility` — 伤害技能基类，封装伤害类型、等级曲线、Debuff 参数，统一构造 `FDamageEffectParams` 并施加。
- [`XSProjectileSpellAbility`](XSGASStudy/ASC/Abilities/XSProjectileSpellAbility.h) — 投射物法术基类，`SpawnProjectile` 生成 `AXSProjectileActor`，支持 `NumProjectiles` 多发与扇形分布。
- `XSFireBoltAbility` — 火球术，覆写投射物生成实现多发/锁定。
- `XSBeamSpell` — 光束/链式闪电类技能（配合 `GetLiveEnemiesWithinRadius` / `GetClosestTargets` 做链式目标选取）。

配套 AbilityTask：

- `AbilityTask_TargetDataUnderMouse` — 拾取鼠标下的目标点/目标（生成并复制 TargetData）。
- `AbilityTask_RotateToTargetData` — 朝目标方向旋转角色。
- `AsyncAction_WaitCooldownChange` — 蓝图异步节点，监听冷却标签变化以驱动 UI 冷却转圈。

### 5. 伤害计算管线

文件：[`ExecCalc_Damage.cpp`](XSGASStudy/ASC/ExecCalc/ExecCalc_Damage.cpp)

自定义 `UGameplayEffectExecutionCalculation`，捕获属性如下（来源 Source / 目标 Target）：

| 捕获自 Source                                           | 捕获自 Target                                                                        |
| ---------------------------------------------------- | --------------------------------------------------------------------------------- |
| ArmorPenetration、CriticalHitChance、CriticalHitDamage | Armor、BlockChance、CriticalHitResistance、Fire/Lightning/Arcane/Physical Resistance |

结算流程（典型）：

1. 按伤害类型（GameplayTag）累加 SetByCaller 的各类型伤害。
2. 依 `DamageTypesToResistances` 应用对应抗性减免。
3. **格挡**：按 `BlockChance` 概率判定，命中则伤害减半，并写入 Context（`SetIsBlockedHit`）。
4. **护甲**：护甲经 `ArmorPenetration` 穿透后，结合职业曲线表（`DamageCalculationCoefficients`）系数进行减伤。
5. **暴击**：`CriticalHitChance` 对抗 `CriticalHitResistance` 判定，命中则 `伤害*CritDamage`，写入 Context（`SetIsCriticalHit`）。
6. **减益判定**：按 `Debuff.Chance` 决定是否触发，并把 Damage/Duration/Frequency 写入 Context。
7. 最终值写入 Meta 属性 `IncomingDamage`，交由 `PostGameplayEffectExecute` 结算扣血。

派生属性（次级属性依赖主属性）由 ModifierMagnitudeCalculation 计算：

- [`MMC_MaxHealth`](XSGASStudy/ASC/ModMagCalc/MMC_MaxHealth.h) — 由 Vigor + 等级决定最大生命。
- `MMC_MaxMana` — 由 Intelligence + 等级决定最大法力。

伤害的命中标记、暴击、Debuff 等额外信息挂在自定义的 `FGameplayEffectContext`（[`XSAbilitySystemGlobals`](XSGASStudy/ASC/XSAbilitySystemGlobals.h) 提供分配），由 `XSGASFunctionLibrary` 的 `IsBlockedHit/IsCriticalHit/GetDamageType/...` 一组存取器读写。

### 6. 数据驱动配置（DataAsset）

| DataAsset                                                            | 作用                                                                                                     |
| -------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| [`XSCharacterClassInfo`](XSGASStudy/ASC/Data/XSCharacterClassInfo.h) | 按 `ECharacterClass`（Player / Cactus / Beholder / TurtleShell）配置默认主/次/关键属性 GE、起始技能、伤害系数曲线表、击杀经验奖励       |
| [`LevelUpInfo`](XSGASStudy/ASC/Data/LevelUpInfo.h)                   | 等级曲线：每级所需经验 `LevelUpRequirement`、属性点 `AttributePointAward`、技能点 `SkillPointAward`；`FindLevelForXP` 反查等级 |
| [`AbilityInfo`](XSGASStudy/ASC/Data/AbilityInfo.h)                   | 技能图标/标签/冷却标签/类型等元数据，供技能菜单 UI 使用                                                                        |
| [`XSAttributesInfo`](XSGASStudy/ASC/Data/XSAttributesInfo.h)         | 属性的展示信息（图标、名称、描述），供属性菜单 UI 使用                                                                          |

配套 **CurveTable**（`Content/Blueprint/ASC/Data/`），把数值曲线从代码中剥离：

| CurveTable                         | 作用                             |
| ---------------------------------- | ------------------------------ |
| `CT_Damage`                        | 各技能按等级的基础伤害曲线                  |
| `CT_Cost`                          | 各技能按等级的耗蓝曲线                    |
| `CT_DamageCalculationCoefficients` | 护甲减伤的职业系数曲线（供 ExecCalc 护甲减伤计算） |
| `CT_XP_Reward`                     | 击杀经验奖励曲线                       |

### 7. 角色与 AI

- [`AXSCharacterBase`](XSGASStudy/Character/Core/XSCharacterBase.h)：
  - 实现 `IAbilitySystemInterface` + `ICombatInterface`。
  - 武器骨骼插槽（`Weapon`、各攻击/发射插槽名）、攻击蒙太奇 `FTaggedMontage` 列表。
  - 默认属性初始化（`InitializeDefaultAttributes` 应用 Primary/Secondary/Vital GE）。
  - 死亡处理：`MulticastHandleDeath`（多播）、`Dissolve` 溶解材质特效（`StartDissolveTimeline` 蓝图实现）。
  - 受击/眩晕：`StunTagChanged`、`bIsStunned`（复制）、`bIsBeingShocked`（被电击）。
  - 减益 Niagara 组件 `DebuffNiagaraComponent`。
- [`AXSEnemy`](XSGASStudy/Character/XSEnemy.h)：头顶血条 `WidgetComponent`、高亮材质、行为树驱动的 `AXSAIController`、战斗目标 `CombatTarget`、向 UI 广播血量变化的一组 `FOnCharacterAttributeChangedSignature` 委托。
- `AXSCharacter`（玩家）：相机/移动相关，ASC 在 `PossessedBy`（服务器）与 `OnRep_PlayerState`（客户端）双端初始化。

**行为树 AI（`Content/Blueprint/AI/`，纯蓝图实现）**：`BP_XSAIController` 运行 `BT_EnemyBehaviorTree`，黑板为 `BB_EnemyBlackboard`。

- `BTS_FindNearestPlayer`（Service）：持续更新最近玩家为战斗目标。
- `BTT_Task_GoAroundTarget`（Task）：朝目标绕行走位（拉开站位 / 绕后）。
- `BTT_Task_Attack`（Task）：进入攻击范围后激活 `GA_XSMeleeAttack` 近战技能。

> `ECharacterClass` 枚举包含 Player / Cactus / Beholder / TurtleShell，但当前 `Content` 中仅 **TurtleShell** 有落地的具体敌人蓝图（`BP_EnemyTurtleShell`），其余为预留职业。

### 8. 输入系统

基于 **Enhanced Input** + **GameplayTag 标签化**：

- [`XSInputConfig`](XSGASStudy/Input/XSInputConfig.h)：`InputAction` ↔ `InputTag` 的映射表。
- [`XSEnhancedInputComponent`](XSGASStudy/Input/XSEnhancedInputComponent.h)：模板方法 `BindAbilityActions`，把每个带标签的输入统一绑定到 Pressed/Released/Held 回调。
- [`AXSPlayerController`](XSGASStudy/Player/XSPlayerController.h)：
  - **点击移动**：短按生成样条路径自动寻路（`BuildSplinePath` + `AutoRun`），长按持续朝光标移动。
  - **光标追踪**：`CursorTrace` 高亮敌人（`IEnemyInterface`）。
  - **技能输入**：`AbilityInputTag{Pressed/Released/Held}` 透传给 ASC。
  - **相机控制**：滚轮调节弹簧臂长度（Min/Max/Step）。
  - **伤害飘字**：`ShowDamageNumber`（Client RPC）生成 `UDamageTextComponent`。
  - 点击地面的 Niagara 反馈特效。

### 9. UI 架构（Widget Controller）

- [`XSHUD`](XSGASStudy/UI/HUD/XSHUD.h)：`InitOverlay` 创建主界面 Widget，并惰性创建/缓存三个 Controller。
- [`XSWidgetController`](XSGASStudy/UI/Controller/Core/XSWidgetController.h)（基类）：持有 `PlayerController / PlayerState / ASC / AttributeSet`（`FWidgetControllerParams`），提供 `BroadcastInitialValues` 与 `BindCallbacksToDependencies`。
- 三个具体 Controller：
  - `OverlayWidgetController` — 血条/蓝条、技能槽、经验条、消息提示（`XSEffectMessages` 数据表驱动拾取/提示）。
  - `AttributeMenuWidgetController` — 属性面板，配合 `XSAttributesInfo` 展示并响应加点。
  - `SkillMenuWidgetController` — 技能树/装备面板，响应技能解锁、加点、装备到槽位。
- `DamageTextComponent` — 世界空间伤害飘字组件。

UI 与逻辑解耦：Controller 用动态多播委托把数据推给 UMG 蓝图，蓝图不直接读 GAS。

### 10. 函数库与全局单例

[`XSGASFunctionLibrary`](XSGASStudy/XSGASFunctionLibrary.h) 提供大量蓝图可调用静态函数：

- **WidgetController 获取**：`GetXSOverLayWidgetController` 等。
- **职业默认值**：`InitializeDefaultAttributes`、`GiveStartupAbilities`、`GetCharacterClassInfo`、`GetXPRewardForClassAndLevel`。
- **GE Context 读写**：`IsBlockedHit / IsCriticalHit / IsSuccessfulDebuff / GetDamageType / GetDebuff*` 及对应 Setter。
- **伤害施加**：`ApplyDamageEffect(FDamageEffectParams)` —— 统一的伤害入口。
- **范围/目标查询**：`GetLivePlayersWithinRadius`、`GetLiveEnemiesWithinRadius`、`GetClosestTargets`、`EvenlySpacedRotators`（扇形投射物方向）。

辅助：[`XSAssetManager`](XSGASStudy/XSAssetManager.h)（`StartInitialLoading` 时初始化原生标签）、[`XSGASLog`](XSGASStudy/Log/XSGASLog.h)（自定义日志分类）。

### 11. 蓝图侧系统（含无独立 C++ 类的纯蓝图实现）

部分系统主要由 `Content/` 蓝图实现，C++ 仅提供基类或状态位（或完全不参与），同样是项目的组成部分：

- **GameplayCue 表现层**（`Content/Blueprint/ASC/GameplayCueNotifies/`）：`GC_ShockBurst` / `GC_ShockLoop` / `GC_ShockLoop2` 等 GameplayCue Notify，负责电击/闪电类技能的特效与音效表现。C++ 侧仅保留 `bIsBeingShocked`、`SetInShockLoop` 等状态位（[`XSCharacterBase`](XSGASStudy/Character/Core/XSCharacterBase.h) / [`CombatInterface`](XSGASStudy/Interface/CombatInterface.h)），具体表现由 Cue 在客户端驱动——符合 GAS「逻辑用 GE/Tag、表现用 Cue」的分层。
- **相机遮挡淡出（Fade，纯蓝图）**（`Content/Blueprint/Actor/Fade/`）：`BP_FadeActor` + `BI_FadeInterface` 接口 + `M_WorldGridMaterial_Fade` 溶解材质 + `SM_FadeBox`，实现当遮挡物挡在相机与角色之间时自动淡出。**该系统无对应 C++ 类**。
- **事件驱动被动技能**（`Content/Blueprint/ASC/Player/Ability/Passive/`）：`GA_ListenForEvent` 监听 GameplayEvent，触发 `GE_EventBasedEffect`（如击杀攒经验）。C++ 的 [`XSAttributeSet`](XSGASStudy/ASC/Core/XSAttributeSet.cpp) 在 `HandleIncomingXP` 相关注释中印证了这一来源。
- **AnimNotify 蒙太奇事件**（`Content/Blueprint/AnimNotifies/`）：`AN_MontageEvent` 在攻击蒙太奇的特定帧发送 GameplayEvent，用于精确控制命中判定 / 投射物生成时机。
- **拾取物与场景效果 Actor**（`Content/Blueprint/Actor/Effect/`）：基于 C++ [`XSEffectActor`](XSGASStudy/Actor/XSEffectActor.h) 的具体实例——`BP_HealthPotion`（回血）、`BP_ManaPotion`（回蓝）、`BP_Fire` + `GE_Fire`（火焰地块持续伤害）。

---

## 典型数据流

**释放一个投射物伤害技能（如火球术）：**

```
玩家按下技能键（InputTag.1）
  → XSPlayerController::AbilityInputTagPressed
  → XSAbilitySystemComponent::AbilityInputTagPressed → TryActivateAbility
  → XSFireBoltAbility::ActivateAbility
      → AbilityTask_TargetDataUnderMouse 拾取目标点
      → SpawnProjectile 生成 AXSProjectileActor（可多发/扇形）
  → 投射物命中 → 通过 XSGASFunctionLibrary::ApplyDamageEffect 施加 GE
  → ExecCalc_Damage 结算（抗性/格挡/护甲/暴击/Debuff）→ 写入 Meta.IncomingDamage
  → XSAttributeSet::PostGameplayEffectExecute → HandleIncomingDamage
      → 扣减 Health、判定死亡、触发 HitReact、施加 Debuff、发送 XP 事件
      → XSPlayerController::ShowDamageNumber 显示伤害飘字
  → OverlayWidgetController 监听 Health 变化 → 广播给 UMG 更新血条
```

**升级流程：**

```
击杀敌人 → 发送 XP 事件 → Meta.IncomingXP
  → HandleIncomingXP → LevelUpInfo::FindLevelForXP 计算新等级
  → 奖励 AttributePoints / SkillPoints
  → XSAbilitySystemComponent::UpdateAbilityStatuses 解锁新技能
  → UI 经验条 / 技能树刷新
```

---
