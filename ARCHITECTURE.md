# XSGASStudy 架构与逻辑关系图

> 本文用多张聚焦的 Mermaid 图分维度描述项目逻辑关系，避免单张大图节点拥挤、文字重叠。
> 每张图前有说明，建议在支持 Mermaid 的查看器（VS Code + Mermaid 插件、Typora、GitHub 等）中查看。

## 目录

1. [模块分层总览](#1-模块分层总览)
2. [GAS 核心类关系](#2-gas-核心类关系)
3. [角色与接口继承关系](#3-角色与接口继承关系)
4. [输入到技能激活流程](#4-输入到技能激活流程)
5. [伤害结算管线（时序图）](#5-伤害结算管线时序图)
6. [属性初始化与派生关系](#6-属性初始化与派生关系)
7. [升级与技能解锁流程](#7-升级与技能解锁流程)
8. [UI 数据流（WidgetController）](#8-ui-数据流widgetcontroller)
9. [技能槽装备流程](#9-技能槽装备流程)
10. [GameplayTag 标签体系](#10-gameplaytag-标签体系)
11. [网络复制与 RPC 调用](#11-网络复制与-rpc-调用)
12. [敌人行为树 AI 结构](#12-敌人行为树-ai-结构)
13. [GameplayCue 表现链](#13-gameplaycue-表现链)
14. [相机遮挡淡出（Fade）](#14-相机遮挡淡出fade)

---

## 1. 模块分层总览

按职责分层，箭头表示依赖/调用方向。

```mermaid
flowchart TD
    subgraph Input["输入层"]
        IC["XSInputConfig<br/>标签↔输入映射"]
        EIC["XSEnhancedInputComponent<br/>绑定能力输入"]
    end

    subgraph Control["控制层"]
        PC["XSPlayerController<br/>移动/光标/技能输入"]
        AIC["XSAIController<br/>行为树驱动"]
        GM["XSGameModeBase"]
    end

    subgraph Pawn["角色层"]
        Base["XSCharacterBase<br/>GAS 宿主基类"]
        Player["XSCharacter 玩家"]
        Enemy["XSEnemy 敌人"]
        PS["XSPlayerState<br/>玩家 ASC/属性宿主"]
    end

    subgraph GAS["能力系统层"]
        ASC["XSAbilitySystemComponent"]
        AS["XSAttributeSet"]
        ABI["Abilities 技能族"]
        EXE["ExecCalc_Damage"]
        MMC["MMC 派生属性"]
    end

    subgraph Data["数据驱动层"]
        CCI["XSCharacterClassInfo"]
        LUI["LevelUpInfo"]
        ABInfo["AbilityInfo"]
        AttrInfo["XSAttributesInfo"]
    end

    subgraph UI["表现层"]
        HUD["XSHUD"]
        WC["WidgetControllers"]
        DT["DamageTextComponent"]
        CUE["GameplayCue Notifies<br/>GC_Shock* 特效/音效"]
    end

    subgraph Util["全局工具层"]
        FL["XSGASFunctionLibrary"]
        Tags["XSGameplayTags 单例"]
        AM["XSAssetManager"]
    end

    IC --> EIC --> PC
    PC --> ASC
    AIC --> Enemy
    GM --> PS

    Player --> Base
    Enemy --> Base
    Base --> ASC
    Base --> AS
    PS --> ASC
    PS --> AS

    ASC --> ABI
    ABI --> EXE
    AS --> EXE
    AS --> MMC

    Base --> Data
    FL --> Data
    EXE --> CCI

    HUD --> WC
    WC --> ASC
    WC --> AS
    PC --> DT
    ASC -.触发 Cue.-> CUE

    AM --> Tags
    ASC -.读取.-> Tags
    EXE -.读取.-> Tags
    FL -.读取.-> Tags
```

---

## 2. GAS 核心类关系

ASC、AttributeSet、技能、计算类之间的归属与调用关系。

```mermaid
flowchart LR
    subgraph Host["宿主"]
        PS["XSPlayerState"]
        Enemy["XSEnemy"]
    end

    ASC["XSAbilitySystemComponent"]
    AS["XSAttributeSet"]

    PS -->|拥有| ASC
    PS -->|拥有| AS
    Enemy -->|拥有| ASC
    Enemy -->|拥有| AS

    subgraph Abilities["技能体系"]
        GA["XSGameplayAbility<br/>基类: 输入标签/描述/耗蓝/冷却"]
        DGA["XSDamageGameplayAbility<br/>伤害基类"]
        PSA["XSProjectileSpellAbility<br/>投射物"]
        FB["XSFireBoltAbility"]
        BEAM["XSBeamSpell 光束链式"]
    end

    GA --> DGA
    DGA --> PSA
    PSA --> FB
    DGA --> BEAM

    ASC -->|授予/激活| GA

    subgraph Calc["计算与效果"]
        EXE["ExecCalc_Damage<br/>伤害执行计算"]
        MH["MMC_MaxHealth"]
        MM["MMC_MaxMana"]
    end

    DGA -->|施加 GE| EXE
    EXE -->|读取捕获属性| AS
    EXE -->|写入| Meta["Meta.IncomingDamage"]
    Meta --> AS
    MH -->|计算 MaxHealth| AS
    MM -->|计算 MaxMana| AS

    subgraph Tasks["AbilityTask"]
        T1["TargetDataUnderMouse"]
        T2["RotateToTargetData"]
        T3["AsyncAction_WaitCooldownChange"]
    end

    PSA --> T1
    PSA --> T2
    ASC -.冷却变化.-> T3
```

---

## 3. 角色与接口继承关系

类继承（实线空心箭头）与接口实现（虚线）。

```mermaid
classDiagram
    class ACharacter
    class IAbilitySystemInterface
    class ICombatInterface
    class IEnemyInterface
    class IPlayerInterface

    class AXSCharacterBase {
        +GetAbilitySystemComponent()
        +InitializeDefaultAttributes()
        +AddCharacterAbilities()
        +Die() / MulticastHandleDeath()
        +StunTagChanged()
        #DefaultPrimaryAttributes : GE
        #DefaultSecondaryAttributes : GE
        #DefaultVitalAttributes : GE
    }
    class AXSCharacter {
        玩家角色
        相机/移动
    }
    class AXSEnemy {
        +HighlightActor()
        +SetCombatTarget()
        BehaviorTree / AIController
        头顶血条 Widget
    }
    class AXSPlayerState {
        ASC + AttributeSet 宿主
        XP / Level
    }

    ACharacter <|-- AXSCharacterBase
    IAbilitySystemInterface <|.. AXSCharacterBase
    ICombatInterface <|.. AXSCharacterBase
    AXSCharacterBase <|-- AXSCharacter
    AXSCharacterBase <|-- AXSEnemy
    IEnemyInterface <|.. AXSEnemy
    IPlayerInterface <|.. AXSCharacter
```

---

## 4. 输入到技能激活流程

从按键到技能生效的完整调用链。

```mermaid
flowchart TD
    Key["玩家按键<br/>(LMB/RMB/1..8)"] --> EIC["XSEnhancedInputComponent<br/>BindAbilityActions"]
    EIC --> Cb{"输入阶段"}
    Cb -->|Pressed| P["PC::AbilityInputTagPressed"]
    Cb -->|Held| H["PC::AbilityInputTagHeld"]
    Cb -->|Released| R["PC::AbilityInputTagReleased"]

    P --> ASCp["ASC::AbilityInputTagPressed"]
    H --> ASCh["ASC::AbilityInputTagHeld"]
    R --> ASCr["ASC::AbilityInputTagReleased"]

    ASCp --> Spec["按 InputTag 查找<br/>GameplayAbilitySpec"]
    Spec --> Try["TryActivateAbility"]
    Try --> Act["XSGameplayAbility::ActivateAbility"]

    Act --> Cost["CommitAbility<br/>检查耗蓝/冷却"]
    Cost -->|成功| Logic["技能逻辑<br/>(如 SpawnProjectile)"]
    Cost -->|失败| End1["取消激活"]

    Logic --> Target["AbilityTask_TargetDataUnderMouse<br/>拾取目标"]
    Target --> Apply["生成投射物 / 施加伤害 GE"]
    Apply --> EndOk["EndAbility"]
```

---

## 5. 伤害结算管线（时序图）

一次命中从施加 GE 到血量更新的完整时序。

```mermaid
sequenceDiagram
    autonumber
    participant ProJ as 投射物/技能
    participant FL as XSGASFunctionLibrary
    participant TASC as 目标 ASC
    participant EXE as ExecCalc_Damage
    participant AS as 目标 AttributeSet
    participant PC as 玩家 Controller
    participant UI as OverlayWidgetController

    ProJ->>FL: ApplyDamageEffect(FDamageEffectParams)
    FL->>TASC: ApplyGameplayEffectSpecToSelf
    TASC->>EXE: Execute_Implementation
    EXE->>AS: 捕获 Armor/Block/抗性 等
    Note over EXE: 抗性减免 → 格挡(减半)<br/>→ 护甲(穿透/曲线)<br/>→ 暴击 → Debuff 判定
    EXE->>AS: 写入 Meta.IncomingDamage
    AS->>AS: PostGameplayEffectExecute → HandleIncomingDamage
    AS->>AS: 扣减 Health / 判定死亡
    AS->>PC: ShowDamageNumber (Client RPC)
    PC->>PC: 生成 DamageTextComponent 飘字
    AS-->>UI: Health 属性变化广播
    UI-->>UI: 更新血条 (UMG)
```

---

## 6. 属性初始化与派生关系

主属性 → 派生次级属性 → 关键属性的依赖链，以及初始化来源。

```mermaid
flowchart LR
    subgraph Source["初始化来源"]
        CCI["XSCharacterClassInfo<br/>按职业配置 GE"]
        GEp["DefaultPrimaryAttributes GE"]
        GEs["DefaultSecondaryAttributes GE"]
        GEv["DefaultVitalAttributes GE"]
    end

    CCI --> GEp
    CCI --> GEs
    CCI --> GEv

    subgraph Primary["主属性"]
        STR["力量 Strength"]
        INT["智力 Intelligence"]
        RES["韧性 Resilience"]
        VIG["精力 Vigor"]
    end

    subgraph Secondary["次级属性 (派生)"]
        ARM["护甲 Armor"]
        BLK["格挡 BlockChance"]
        CRIT["暴击系列"]
        MAXH["最大生命 MaxHealth"]
        MAXM["最大法力 MaxMana"]
        REG["生命/法力回复"]
    end

    subgraph Vital["关键属性"]
        HP["当前生命 Health"]
        MP["当前法力 Mana"]
    end

    GEp --> Primary
    GEs --> Secondary
    GEv --> Vital

    VIG -->|MMC_MaxHealth| MAXH
    INT -->|MMC_MaxMana| MAXM
    RES --> ARM
    MAXH -->|上限钳制| HP
    MAXM -->|上限钳制| MP
```

---

## 7. 升级与技能解锁流程

```mermaid
flowchart TD
    Kill["击杀敌人"] --> XPEvt["发送 XP GameplayEvent"]
    XPEvt --> Meta["Meta.IncomingXP"]
    Meta --> Handle["AttributeSet::HandleIncomingXP"]
    Handle --> Find["LevelUpInfo::FindLevelForXP<br/>计算新等级"]
    Find --> Cmp{"等级提升?"}
    Cmp -->|否| Acc["仅累计经验"]
    Cmp -->|是| Reward["奖励 AttributePoints<br/>+ SkillPoints"]
    Reward --> Upd["ASC::UpdateAbilityStatuses(Level)"]
    Upd --> Status["技能状态更新<br/>Locked→Eligible→Unlocked"]
    Status --> Notify["AbilityStatusChanged 广播"]
    Reward --> UInotify["经验条 / 等级 UI 刷新"]
    Notify --> SkillUI["技能树 UI 刷新"]
```

---

## 8. UI 数据流（WidgetController）

C++ 监听 GAS 变化 → 委托广播 → UMG 蓝图呈现。

```mermaid
flowchart LR
    subgraph GASsrc["数据源 (GAS)"]
        AS["AttributeSet<br/>属性变化"]
        ASC["ASC<br/>技能/标签/状态"]
    end

    HUD["XSHUD<br/>创建并缓存 Controller"]

    subgraph Controllers["WidgetController 层"]
        WCBase["XSWidgetController 基类<br/>PC/PS/ASC/AS 参数"]
        OWC["OverlayWidgetController<br/>血蓝条/经验/技能槽/消息"]
        AWC["AttributeMenuWidgetController<br/>属性面板"]
        SWC["SkillMenuWidgetController<br/>技能树/装备"]
    end

    subgraph Widgets["UMG 蓝图 (纯展示)"]
        Overlay["主界面 Overlay"]
        AttrMenu["属性菜单"]
        SkillMenu["技能菜单"]
    end

    HUD --> OWC
    HUD --> AWC
    HUD --> SWC
    WCBase --> OWC
    WCBase --> AWC
    WCBase --> SWC

    AS -->|属性变化回调| OWC
    AS -->|属性变化回调| AWC
    ASC -->|状态/装备委托| SWC
    ASC -->|EffectAssetTags| OWC

    OWC -->|动态多播委托| Overlay
    AWC -->|动态多播委托| AttrMenu
    SWC -->|动态多播委托| SkillMenu

    AttrInfo["XSAttributesInfo"] -.元数据.-> AWC
    ABInfo["AbilityInfo"] -.元数据.-> SWC
```

---

## 9. 技能槽装备流程

服务端权威 + 客户端回传的装备逻辑。

```mermaid
sequenceDiagram
    autonumber
    participant W as 技能菜单 UMG
    participant SWC as SkillMenuWidgetController
    participant ASC as XSAbilitySystemComponent (Server)
    participant C as 客户端

    W->>SWC: 请求装备技能到槽位
    SWC->>ASC: ServerEquipAbility(AbilityTag, Slot)
    Note over ASC: SlotIsEmpty? 检查槽位
    ASC->>ASC: ClearAbilitiesOfSlot(Slot)
    ASC->>ASC: AssignSlotToAbility(Spec, Slot)
    ASC->>C: ClientEquipAbility(Tag, Status, Slot, PrevSlot)
    C->>SWC: AbilityEquipped 委托广播
    SWC->>W: 刷新技能槽 UI
```

---

## 10. GameplayTag 标签体系

`FXSGameplayTags` 单例的标签分组，以及两张关键映射表。

```mermaid
flowchart TD
    AM["XSAssetManager::StartInitialLoading"] --> Init["InitializeNativeGameplayTags()"]
    Init --> Singleton["FXSGameplayTags 单例"]

    Singleton --> G1["Attributes.*<br/>Primary/Secondary/Vital/Resistance"]
    Singleton --> G2["InputTag.*<br/>LMB/RMB/1..8/Passive"]
    Singleton --> G3["Damage.*<br/>Fire/Lightning/Arcane/Physical"]
    Singleton --> G4["Abilities.*<br/>Status/Type/具体技能"]
    Singleton --> G5["Cooldown.*"]
    Singleton --> G6["Debuff.*<br/>类型 + Chance/Damage/Duration/Frequency"]
    Singleton --> G7["Montage.Attack.*"]
    Singleton --> G8["Player.Block.*<br/>输入/光标阻断"]

    Singleton --> M1["映射表: DamageTypesToResistances<br/>伤害类型 → 抗性属性"]
    Singleton --> M2["映射表: DamageTypesToDebuffs<br/>伤害类型 → 减益"]

    M1 -.被读取.-> EXE["ExecCalc_Damage"]
    M2 -.被读取.-> EXE
    G3 -.被读取.-> EXE
```

---

## 11. 网络复制与 RPC 调用

项目按多人游戏标准设计：**服务端权威**——所有改变游戏状态的操作都在服务器执行，客户端只发请求、收结果。下面分三张图说明，避免单图拥挤。

### 11.1 复制载体与角色权威总览

ASC/属性的归属、复制模式，以及客户端/服务器的职责边界。

```mermaid
flowchart TD
    subgraph Server["服务器 (权威端 Authority)"]
        direction TB
        SPS["XSPlayerState<br/>ASC + AttributeSet<br/>SetIsReplicated(true)<br/>复制模式: Mixed"]
        SEnemy["XSEnemy<br/>ASC + AttributeSet<br/>复制模式: Minimal"]
        SCalc["权威计算<br/>ExecCalc 伤害 / 升级 / 加点"]
    end

    subgraph Client["客户端 (本地表现端)"]
        direction TB
        CPC["XSPlayerController<br/>bReplicates=true<br/>输入采集 / 飘字 / UI"]
        CUI["WidgetController + UMG"]
        CProxy["其他玩家/敌人<br/>模拟代理 SimulatedProxy"]
    end

    SCalc -->|修改属性| SPS
    SCalc -->|修改属性| SEnemy

    SPS ==>|属性复制 OnRep| CUI
    SEnemy ==>|血量复制 OnRep| CUI
    SPS -. "Mixed: 自身GE全量,<br/>他人仅Tag/Cue" .-> CProxy
    SEnemy -. "Minimal: 只复制Tag/Cue<br/>(AI无需完整GE)" .-> CProxy

    CPC -->|Server RPC 请求| SCalc
    SPS ==>|Client RPC / OnRep| CPC
```

> **设计要点**：玩家 ASC 用 **Mixed** 模式（自己的 GameplayEffect 完整复制给拥有者，对其他客户端只复制 Tag/Cue，省带宽）；敌人 ASC 用 **Minimal** 模式（AI 不被玩家直接拥有，只需复制 Tag 和 Cue 驱动表现）。这是 GAS 三种复制模式（Full / Mixed / Minimal）的典型取舍。

### 11.2 三类 RPC 与复制属性清单

项目里实际使用的 RPC 方向与复制属性，来自源码。

```mermaid
flowchart LR
    subgraph SRPC["Server RPC (客户端 → 服务器, Reliable)"]
        S1["ServerUpgradeAttribute<br/>升级主属性"]
        S2["ServerSpendSkillPoint<br/>花费技能点"]
        S3["ServerEquipAbility<br/>装备技能到槽位"]
        S4["ServerSetReplicatedTargetData<br/>上传鼠标目标数据"]
    end

    subgraph CRPC["Client RPC (服务器 → 拥有客户端, Reliable)"]
        C1["ClientEquipAbility<br/>装备结果回传"]
        C2["ClientEffectApplied<br/>效果Tag回传(驱动UI提示)"]
        C3["ClientUpdateAbilityStatus<br/>技能状态更新"]
        C4["ShowDamageNumber<br/>伤害飘字"]
    end

    subgraph MRPC["Multicast RPC (服务器 → 所有客户端, Reliable)"]
        M1["MulticastHandleDeath<br/>死亡: 布偶化/溶解/特效"]
    end

    subgraph REP["复制属性 (OnRep / DOREPLIFETIME)"]
        R1["AttributeSet 全部属性<br/>REPNOTIFY_Always"]
        R2["PlayerState: Level / XP<br/>AttributePoints / SkillPoints"]
        R3["Character: bIsStunned<br/>bIsBeingShocked"]
    end

    SRPC -->|服务器执行后| REP
    SRPC -->|结果| CRPC
    REP -->|OnRep 回调| UI["UI / 表现更新"]
    CRPC --> UI
    MRPC --> UI
```

### 11.3 GAS 预测与目标数据复制（一次技能释放的网络时序）

GAS 内置的 **客户端预测（Client Prediction）** 机制：本地先行表现，服务器校正。以一次需要鼠标目标的技能为例。

```mermaid
sequenceDiagram
    autonumber
    participant CL as 客户端 (Owning)
    participant ASCc as ASC (客户端)
    participant ASCs as ASC (服务器/权威)
    participant SV as 服务器逻辑

    CL->>ASCc: 按键 InputTag → AbilityInputTagPressed
    Note over ASCc: 生成 PredictionKey<br/>本地先行激活(预测)
    ASCc->>ASCc: AbilityTask 拾取鼠标目标
    ASCc->>ASCs: ServerSetReplicatedTargetData(带 PredictionKey)
    ASCc-->>CL: 本地立即播放蒙太奇/特效(预测表现)

    ASCs->>ASCs: CallReplicatedTargetDataDelegatesIfSet
    ASCs->>SV: 服务器用目标数据执行技能(权威)
    SV->>SV: 施加伤害 GE → ExecCalc 结算
    SV->>ASCs: ConsumeClientReplicatedTargetData
    Note over ASCs,ASCc: 服务器属性变化 → OnRep 复制回客户端<br/>预测正确则无感, 错误则校正回滚
```

> **设计要点**：输入按下/松开通过 `InvokeReplicatedEvent(InputPressed/Released, ..., ActivationPredictionKey)` 在预测键下同步；目标数据用 `ServerSetReplicatedTargetData` 上传，服务器 `Consume` 后做权威结算。这样既有本地零延迟手感，又保证服务器权威防作弊。

---

## 12. 敌人行为树 AI 结构

敌人 AI 由 `Content/Blueprint/AI/` 下的行为树资产驱动（纯蓝图），C++ 侧仅 `XSAIController` 启动行为树、`XSEnemy` 提供战斗目标接口。

```mermaid
flowchart TD
    AIC["BP_XSAIController<br/>(继承 AXSAIController)"] --> Run["RunBehaviorTree"]
    Run --> BT["BT_EnemyBehaviorTree"]
    BB["BB_EnemyBlackboard<br/>(TargetToFollow / 距离等)"] -.读写.-> BT

    BT --> SVC["Service: BTS_FindNearestPlayer<br/>周期性更新最近玩家为目标"]
    SVC --> BB

    BT --> Sel{"距离判定<br/>(攻击范围内?)"}
    Sel -->|否| Around["Task: BTT_Task_GoAroundTarget<br/>绕行/拉开站位走位"]
    Sel -->|是| Atk["Task: BTT_Task_Attack<br/>激活 GA_XSMeleeAttack"]

    Atk --> GA["GA_XSMeleeAttack<br/>(近战技能, 走 GAS)"]
    GA --> Dmg["施加 GE_EnemyDamage<br/>→ ExecCalc_Damage 结算"]
    Around --> BB
```

---

## 13. GameplayCue 表现链

电击/闪电类技能的**视觉与音效表现**走 GameplayCue，而非逻辑。逻辑（伤害/Tag）与表现（Cue）解耦，是 GAS 的标准分层。

```mermaid
sequenceDiagram
    autonumber
    participant ABI as XSBeamSpell (Electrocute)
    participant TASC as 目标 ASC
    participant TAG as Shock Tag / GameplayCue Tag
    participant CUE as GC_ShockLoop / GC_ShockBurst
    participant CB as 目标 XSCharacterBase

    ABI->>TASC: 施加带 Cue 的 GE / AddGameplayCue
    TASC->>TAG: 增加 Shock 相关 Tag
    TAG->>CB: SetIsBeingShocked(true) (复制)
    TAG->>CUE: OnActive / WhileActive 触发
    Note over CUE: 客户端播放闪电特效 + 音效<br/>(Loop 持续, Burst 单次)
    ABI->>TASC: 效果结束 / 移除 Cue Tag
    TAG->>CUE: OnRemove 停止特效
    TAG->>CB: SetIsBeingShocked(false)
```

> **设计要点**：C++ 只持有 `bIsBeingShocked` / `SetInShockLoop` 等状态位（[`XSCharacterBase`](XSGASStudy/Character/Core/XSCharacterBase.h)、[`CombatInterface`](XSGASStudy/Interface/CombatInterface.h)），具体特效完全交给蓝图 GameplayCue Notify，在客户端本地播放，省网络、易迭代。

---

## 14. 相机遮挡淡出（Fade）

**纯蓝图系统，无对应 C++ 类**。当遮挡物处于相机与玩家之间时，自动淡出避免挡视线。

```mermaid
flowchart LR
    Trace["相机→角色 射线检测<br/>(BP_XSCharacter / Controller 内)"] --> Hit{"命中遮挡物?<br/>(实现 BI_FadeInterface)"}
    Hit -->|是| FadeIn["调用接口 Fade 淡出"]
    Hit -->|否| FadeOut["恢复不透明"]

    FadeIn --> Actor["BP_FadeActor<br/>(实现 BI_FadeInterface)"]
    Actor --> MID["M_WorldGridMaterial_Fade<br/>(MI 动态实例, 控制溶解参数)"]
    MID --> Mesh["SM_FadeBox 等遮挡 Mesh 半透/溶解"]

    BI["BI_FadeInterface<br/>蓝图接口"] -.约定.-> Actor
```

> 该系统与 GAS 主链路解耦，是独立的相机表现增强；如需扩展，让任意遮挡物 Actor 实现 `BI_FadeInterface` 即可纳入淡出逻辑。

---

*以上图基于源码与 `Content` 蓝图资产分析。如需将某张图进一步展开（例如把 ExecCalc_Damage 内部分支细化为独立流程图），可在对应小节继续拆分，保持每张图节点数适中以避免重叠。*
