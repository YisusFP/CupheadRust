# Baroness (`BaronessLevel*`) — Resumen General

- **Scripts (21):** BaronessLevel.cs, BaronessLevelBackgroundChange.cs, BaronessLevelBaroness.cs, BaronessLevelBaronessProjectile.cs, BaronessLevelBaronessProjectileBunch.cs, BaronessLevelCandyCorn.cs, BaronessLevelCandyCornMini.cs, BaronessLevelCastle.cs, BaronessLevelCupcake.cs, BaronessLevelFollowingProjectile.cs, BaronessLevelForegroundChange.cs, BaronessLevelGumball.cs, BaronessLevelGumballProjectile.cs, BaronessLevelJawbreaker.cs, BaronessLevelJawbreakerGhost.cs, BaronessLevelJawbreakerMini.cs, BaronessLevelJellybeans.cs, BaronessLevelMiniBossBase.cs, BaronessLevelPeppermint.cs, BaronessLevelPlatform.cs, BaronessLevelWaffle.cs
- **Controllers (13):** animator_level_baroness_blue_jawbreaker, animator_level_baroness_candycorn, animator_level_baroness_castle, animator_level_baroness_cupcake, animator_level_baroness_follow_projectile, animator_level_baroness_ghost, animator_level_baroness_green_jellybean, animator_level_baroness_mini_candycorn_death, animator_level_baroness_peppermint, animator_level_baroness_pink_jellybean, animator_level_baroness_platform, animator_level_baroness_the_baroness, animator_level_baroness_waffle
- **Escena buscada:** `scene_level_baroness.unity`

## `LevelProperties` (Normal)
```csharp
hp = 430;
				goalTimes = new Level.GoalTimes(120f, 120f, 120f);
				list.Add(new State(10f, new Pattern[1][] { new Pattern[1] }, States.Main, new BaronessVonBonbon(0, 3f, new string[2] { "6,5,7,5.5,7.5,6,6,5", "5,8,5.5,7,5,6,8" }, new MinMax(4f, 6.5f), new MinMax(1f, 1f), 3, 100f, 250, 565f, 0.7f, 0.5f, 5f, new MinMax(7.5f, 8.1f), 0.2f, "H,H,D:2,H,H,D:2.5,H,H,D:1.5"), new Open(3, new string[3] { "1,2,3,4,5", "1,3,5,2,4", "5,4,2,3,1" }), new Jellybeans(7, 300f, 60f, 550f, new MinMax(-101f, -100f), 1f, new string[2] { "R,R,P,R,P,R,P,P", "P,R,P,R,R,P,R,P" }, new MinMax(4.8f, 6.6f), 2f, 5f), new Gumball(270, 2.3f, 500f, new MinMax(2f, 3.5f), new MinMax(3.5f, 5f), 950f, new MinMax(-255f, 450f), 0.23f, new MinMax(600f, 800f), new MinMax(330f, 600f)), new Waffle(250, 1.8f, 1f, new MinMax(2f, 5f), 3f, 0.001f, 425f, 4f, 110f, 380f), new CandyCorn(225, 465f, new string[1] { "Y,N,Y,Y,N,Y,N,Y,Y,N,N,Y,N,Y,Y" }, -150f, 600f, 2f, new MinMax(1.5f, 2.3f), 10, 80f, true), new Cupcake(185, new string[2] { "1000, 1200, 1500, 1300,1100,1050,1400", "1150,1400,1300,1000,1200,1100" }, 1.25f, 200f, 75f, true), new Jawbreaker(1, 245f, 5f, 180, 265f, 2.1f), new Peppermint(325f, new MinMax(4f, 7.7f)), new Platform(180f, 400f, -15f)));
				break;
```

## Clases y Campos Serializados

### `BaronessLevel` : `Level`
```csharp
private LevelProperties.Baroness properties;
private BaronessLevelCastle castle;
private BaronessLevelMiniBossBase currentMiniBoss;
private Sprite _bossPortraitGumball;
private Sprite _bossPortraitWaffle;
private Sprite _bossPortraitCandyCorn;
private Sprite _bossPortraitCupcake;
private Sprite _bossPortraitJawbreaker;
private Sprite _bossPortraitChase;
private string _bossQuoteGumball;
private string _bossQuoteWaffle;
private string _bossQuoteCandyCorn;
private string _bossQuoteCupcake;
private string _bossQuoteJawbreaker;
private string _bossQuoteChase;
```
### `BaronessLevelBackgroundChange` : `AbstractPausableComponent`
```csharp
public B_Axis b_axis;
private int size;
private const float X_OUT = -1280f;
public float speed;
private bool isClouds;
protected bool b_negativeDirection;
protected int b_offset;
protected int b_count = 1;
private BaronessLevelCastle baroness;
private OneTimeScrollingSprite sprite;
public float b_playbackSpeed = 1f;
private GameObject copy;
private Vector3 getOffset;
```
### `BaronessLevelBaroness` : `AbstractCollidableObject`
```csharp
private Transform baronessTossPoint;
private Transform baronessProjectileShootPoint;
private BaronessLevelBaronessProjectileBunch baronessProjectileBunch;
private BaronessLevelFollowingProjectile baronessFollowProjectile;
public Transform shootPoint;
private LevelProperties.Baroness properties;
private BaronessLevelCastle parent;
public bool isEasyFinal;
public int shootCounter;
public int popUpCounter;
public int transformCounter;
public bool shotEnough;
private float health;
private float maxHealth;
private DamageReceiver damageReceiver;
```
### `BaronessLevelBaronessProjectile` : `AbstractProjectile`
```csharp
private Effect deathFX;
private GameObject FX;
private DamageReceiver damageReceiver;
private float health;
```
### `BaronessLevelBaronessProjectileBunch` : `AbstractProjectile`
```csharp
public LevelProperties.Baroness.BaronessVonBonbon properties;
private BaronessLevelCastle parent;
private float velocity;
private bool isActive;
private Vector3 pointAt;
```
### `BaronessLevelCandyCorn` : `BaronessLevelMiniBossBase`
```csharp
private BaronessLevelCandyCornMini miniCandyPrefab;
private LevelProperties.Baroness.CandyCorn properties;
private Transform targetPos;
private DamageDealer damageDealer;
private DamageReceiver damageReceiver;
private float health;
private float speed;
private float bottomPoint;
private int firstIndex;
private bool isTop;
private bool moveY;
private bool firstTime;
private bool justSwitchedMiddle;
private bool movingLeft;
```
### `BaronessLevelCandyCornMini` : `AbstractProjectile`
```csharp
private Effect deathEffect;
private float speed;
private float health;
private Vector3 lastPos;
private Vector3 distFromLeaderX;
private DamageReceiver damageReceiver;
```
### `BaronessLevelCastle` : `LevelProperties.Baroness.Entity`
```csharp
public bool pauseScrolling;
private Action OnDeathEvent__BackingField;
private Transform[] homingRoots;
private SpriteRenderer teeth;
private SpriteRenderer blink;
private BaronessLevelPlatform platform;
private BaronessLevelBaroness baronessPhase1;
private Transform baronessPhase2;
private BaronessLevelPeppermint peppermintPrefab;
private Transform blackCastleHole;
private Transform castlePhase2TopLayer;
private BaronessLevelCupcake cupcakePrefab;
private BaronessLevelWaffle wafflePrefab;
private BaronessLevelGumball gumballPrefab;
private BaronessLevelJawbreaker jawBreakerPrefab;
private BaronessLevelCandyCorn candyCornPrefab;
private BaronessLevelJellybeans greenJellyPrefab;
private BaronessLevelJellybeans pinkJellyPrefab;
private Transform emergePoint;
private Transform pivotPoint;
private GameObject castleCollidePhase2;
private SpriteRenderer castleWallFix;
private int bossIndex;
private int timeIndex;
private int transitionCounter;
private int blinkCounter;
private int blinkCounterMax;
private float setWaitTime;
private float distToGround;
private bool maxMiniBosses;
private bool castleOpen;
private bool baronessPoppedUp;
private bool continueTransition;
private bool inAnimationLoop;
private bool jellyChangeDelay;
private bool openTeeth;
private bool activateForce = true;
private Vector3 originalEmergePos;
private Vector3 originalBaronessPoint;
private AbstractPlayerController player;
```
### `BaronessLevelCupcake` : `BaronessLevelMiniBossBase`
```csharp
private LevelProperties.Baroness.Cupcake properties;
private DamageDealer damageDealer;
private Effect splashPrefab;
private Transform launchOffset;
private BasicProjectile cupcakeProjectile;
private Transform collisionChild;
private Transform deathRoot;
private float health;
private float ySpeedUp = 1800f;
private float ySpeedDown = 2500f;
private float xSpeed;
private float changeXSpeed;
private float offset = 250f;
private bool isGoingDown;
private bool isGoingRight;
private int patternIndex;
private int mainPatternIndex;
```
### `BaronessLevelFollowingProjectile` : `AbstractProjectile`
```csharp
public LevelProperties.Baroness.BaronessVonBonbon properties;
private AbstractPlayerController player;
private Vector3 target;
private BaronessLevelCastle parent;
private bool timesUp;
private bool isActive;
```
### `BaronessLevelForegroundChange` : `AbstractPausableComponent`
```csharp
public const float X_IN = -1280f;
public const float X_OUT = 1280f;
private float spawnY;
private float speed;
private float minSpacing;
private float averageSpacing;
private int sortingOrder;
private ScrollingSpriteInfo[] spritePrefabs;
private BaronessLevelCastle baroness;
private OneTimeScrollingSprite[] sprites;
private List<OneTimeScrollingSprite> currentClones;
private bool bossNotDead;
```
### `BaronessLevelGumball` : `BaronessLevelMiniBossBase`
```csharp
private BaronessLevelGumballProjectile[] projectilePrefabs;
private Transform projectileRoot;
private SpriteRenderer lid;
private SpriteRenderer legs;
private CollisionChild headCollider;
private GameObject headSpark;
private Transform feetDust;
private LevelProperties.Baroness.Gumball properties;
private DamageDealer damageDealer;
private DamageReceiver damageReceiver;
private DamageReceiver damageReceiverChild;
private float health;
private float offTime;
private float onTime;
private bool movingLeft;
private bool slowDown;
```
### `BaronessLevelGumballProjectile` : `AbstractProjectile`
```csharp
private Effect trail;
private Vector2 velocity;
private float gravity;
private bool isDead;
```
### `BaronessLevelJawbreaker` : `BaronessLevelMiniBossBase`
```csharp
private const float ROTATE_FRAME_TIME = 1f / 12f;
private Transform sprite;
private BaronessLevelJawbreakerMini miniBluePrefab;
private BaronessLevelJawbreakerMini miniRedPrefab;
private Transform followPoint;
private BaronessLevelJawbreakerGhost ghostPrefab;
private List<BaronessLevelJawbreakerMini> prefabsList;
private LevelProperties.Baroness.Jawbreaker properties;
private AbstractPlayerController player;
private DamageDealer damageDealer;
private DamageReceiver damageReceiver;
private float health;
private float rotationSpeed;
private bool lookingLeft = true;
private bool isTurning;
private Transform aim;
private Transform targetPos;
private Vector3 spawnPos;
private Vector3 deathPosition;
private Coroutine minisRoutine;
```
### `BaronessLevelJawbreakerGhost` : `AbstractCollidableObject`
```csharp
private const float ROTATE_FRAME_TIME = 1f / 12f;
private Vector3 deathPosition;
private float deathSpeed = 2.3f;
private float sinWaveStrength = 0.4f;
```
### `BaronessLevelJawbreakerMini` : `BaronessLevelMiniBossBase`
```csharp
private const float POSITION_FRAME_TIME = 1f / 12f;
private Transform sprite;
private float rotationSpeed;
private float pathLength;
private int positionsInList = 12;
private bool rotateDeath;
private bool lookingLeft = true;
private bool isTurning;
private DamageDealer damageDealer;
private LevelProperties.Baroness.Jawbreaker properties;
private Vector3 currentPos;
private Transform targetPosition;
private Transform aim;
private List<Vector3> bigPath;
private Quaternion rotate;
```
### `BaronessLevelJellybeans` : `AbstractProjectile`
```csharp
private Effect explosion;
private float health;
private float speed;
private float velocity;
private Vector3 originalPos;
private LevelProperties.Baroness.Jellybeans properties;
private DamageReceiver damageReceiver;
```
### `BaronessLevelMiniBossBase` : `AbstractCollidableObject`
```csharp
public delegate void OnDamageTakenHandler(float damage);
public bool isDying;
public bool startInvisible;
public int layerSwitch = 4;
public BaronessLevelCastle.BossPossibility bossId;
private OnDamageTakenHandler OnDamageTakenEvent__BackingField;
protected float fadeTime = 0.5f;
protected Color endColor;
```
### `BaronessLevelPeppermint` : `ParrySwitch`
```csharp
private DamageDealer damageDealer;
private float speed;
```
### `BaronessLevelPlatform` : `PlatformingLevelPlatformSag`
```csharp
private BaronessLevelCastle castle;
private float speed = 200f;
private int counter;
private int maxCounter;
private LevelProperties.Baroness.Platform properties;
```
### `BaronessLevelWaffle` : `BaronessLevelMiniBossBase`
```csharp
private static float pauseValue;
private Effect explosion;
private Effect explosionReverse;
private WafflePieces[] diagonalPieces;
private WafflePieces[] straightPieces;
private Transform mouth;
private LevelProperties.Baroness.Waffle properties;
private Transform pivotPoint;
private DamageDealer damageDealer;
private DamageReceiver damageReceiver;
private float health;
private float speed;
private float angle;
private float loopSize = 200f;
private bool switchedOn;
private bool pathA;
private bool check;
private bool onBottom;
private bool diagFirst;
private bool isDead;
private bool pivotMovingLeft;
private bool isHitPaused;
private Vector3 startPos;
private Vector3 originalPivotPos;
```
