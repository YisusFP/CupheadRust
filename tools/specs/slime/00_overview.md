# Slime (`SlimeLevel*`) — Resumen General

- **Scripts (6):** SlimeLevel.cs, SlimeLevelLightRay.cs, SlimeLevelQuestionMark.cs, SlimeLevelSlime.cs, SlimeLevelTinySlime.cs, SlimeLevelTombstone.cs
- **Controllers (12):** animator_level_slime_big_slime, animator_level_slime_big_slime_dust, animator_level_slime_big_slime_explode, animator_level_slime_big_slime_shadow, animator_level_slime_question_mark_a, animator_level_slime_small_slime, animator_level_slime_small_slime_dust, animator_level_slime_small_slime_shadow, animator_level_slime_tombstone, animator_level_slime_tombstone_dust, animator_level_slime_tombstone_slam_dust_back, animator_level_slime_tombstone_slam_dust_front
- **Escena buscada:** `scene_level_slime.unity`

## `LevelProperties` (Normal)
```csharp
hp = 1200;
				goalTimes = new Level.GoalTimes(120f, 120f, 120f);
				list.Add(new State(10f, new Pattern[1][] { new Pattern[1] }, States.Main, new Jump(0.2f, 2350f, 840f, 6500f, 2000f, 780f, 6500f, new MinMax(5f, 8f), "HJ,LJ,HJ,LJ,D.5, LJ,RJ,HJ,LJ,HJ,LJ,LJ,HJ,RJ,LJ,LJ", 3), new Punch(0.65f, 0.4f), new Tombstone(950f, new MinMax(2f, 4f), 0.35f, "-130,70,0,130,-70,0", 0.2f, 3.1f, 3.9f, 3.4f)));
				list.Add(new State(0.76f, new Pattern[1][] { new Pattern[0] }, States.BigSlime, new Jump(0.3f, 2850f, 820f, 7500f, 2250f, 760f, 7500f, new MinMax(5f, 8f), "HJ,HJ,LJ,HJ,RJ,LJ,D.5, LJ,HL,LJ,RJ,HJ,LJ,LJ,HJ,LJ,LJ", 2), new Punch(0.65f, 0.4f), new Tombstone(950f, new MinMax(2f, 4f), 0.35f, "-130,70,0,130,-70,0", 0.2f, 3.1f, 3.9f, 3.4f)));
				list.Add(new State(0.31f, new Pattern[1][] { new Pattern[0] }, States.Tombstone, new Jump(0.3f, 2850f, 820f, 7500f, 2250f, 760f, 7500f, new MinMax(5f, 8f), "HJ,HJ,LJ,HJ,RJ,LJ,D.5, LJ,HL,LJ,RJ,HJ,LJ,LJ,HJ,LJ,LJ", 2), new Punch(0.65f, 0.4f), new Tombstone(950f, new MinMax(2f, 4f), 0.35f, "-130,70,0,130,-70,0", 0.2f, 3.1f, 3.9f, 3.4f)));
				break;
```

## Callbacks de Audio (`AnimationEvents`)

- `BigDeathAudio` -> `slime_big_death`, `slime_big_death_voice`
- `BigJumpAudio` -> `slime_big_jump`
- `BigLandAudio` -> `slime_big_land`
- `BigPunchAudio` -> `slime_big_punch`, `slime_big_punch_voice`
- `BlinkAudio` -> `slime_blink`
- `IntroAudio` -> `slime_small_intro_anim`, `slime_tiphat`
- `SmallJumpAudio` -> `slime_small_jump`
- `SmallLandAudio` -> `slime_small_land`
- `SmallStretchPunchAudio` -> `slime_small_stretch_punch`
- `SmallTransformAudio` -> `slime_small_transform`
- `TombstoneTauntsAudio` -> `slime_tombstone_taunts`

## Clases y Campos Serializados

### `SlimeLevel` : `Level`
```csharp
private LevelProperties.Slime properties;
private SlimeLevelSlime smallSlime;
private SlimeLevelSlime bigSlime;
private SlimeLevelTombstone tombStone;
private bool reachedBigSlimeState;
private DamageDealer damageDealer;
private DamageReceiver damageReceiver;
private Sprite _bossPortraitMain;
private Sprite _bossPortraitBigSlime;
private Sprite _bossPortraitTombstone;
private string _bossQuoteMain;
private string _bossQuoteBigSlime;
private string _bossQuoteTombstone;
```
### `SlimeLevelLightRay` : `AbstractPausableComponent`
```csharp
private float holdTime;
private float fadeTime;
private bool startVisible;
```
### `SlimeLevelQuestionMark` : `AbstractProjectile`
### `SlimeLevelSlime` : `LevelProperties.Slime.Entity`
```csharp
private Animator[] questionMarks;
private const float TRANSFORM_MAX_X = 350f;
private Direction facingDirection;
private DamageDealer damageDealer;
private DamageReceiver damageReceiver;
private float onGroundY;
private float shadowY;
private bool wantsToTransform;
private Direction punchDirection;
private bool inAir;
private float velocityY;
private float gravity;
private bool dieOnLand;
private bool deathAudioPlayed;
private bool firstTime = true;
private bool firstPunch;
private bool BigPunchPlaying;
private int jumpsBeforeFirstPunch;
private AbstractPlayerController playerToPunch;
private SpriteRenderer shadow;
private float shadowMaxY;
private SlimeLevelSlime bigSlime;
private SlimeLevelTombstone tombStone;
private Effect explosionPrefab;
private Effect dustPrefab;
private bool isBig;
private float punchMaxX;
private float punchMinX;
private float maxX;
private Transform eyeMaxPosition;
```
### `SlimeLevelTinySlime` : `AbstractCollidableObject`
```csharp
private SpriteRenderer sprite;
private LevelProperties.Slime.Tombstone properties;
private SlimeLevelTombstone parent;
private DamageDealer damageDealer;
private DamageReceiver damageReceiver;
private bool goingRight;
private bool melted;
private float Health;
```
### `SlimeLevelTombstone` : `LevelProperties.Slime.Entity`
```csharp
private const float startY = 550f;
private const float onGroundY = -80f;
private const float maxX = 500f;
private const float fallTime = 0.2f;
private const float crushSlimeY = 70f;
private int offsetIndex;
private bool dealDamage;
private DamageDealer damageDealer;
private DamageReceiver damageReceiver;
private Transform dirt;
private Transform dust;
private Transform dust2;
private Effect dustPrefab;
private SlimeLevelSlime bigSlime;
private SlimeLevelTinySlime tinySlime;
private Effect smashDustBackPrefab;
private Effect smashDustFrontPrefab;
private Direction direction;
public Action onDeath;
private bool wantsToSmash;
```
