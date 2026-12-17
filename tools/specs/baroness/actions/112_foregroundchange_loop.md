# Accion 112: `BaronessLevelForegroundChange.loop_cr`

- **Archivo C#:** `BaronessLevelForegroundChange.cs` (linea 116, base `AbstractPausableComponent`)
- **Metodos incluidos:** `loop_cr`

## Codigo C# exacto
```csharp
	private IEnumerator loop_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, 1f);
		float leadTime = 0f / speed;
		float totalWeight = 0f;
		ScrollingSpriteInfo[] array = spritePrefabs;
		foreach (ScrollingSpriteInfo scrollingSpriteInfo in array)
		{
			totalWeight += scrollingSpriteInfo.weight;
		}
		float spacing = UnityEngine.Random.Range(0f, minSpacing) + MathUtils.ExpRandom(averageSpacing - minSpacing);
		ScrollingSpriteInfo lastSpawned = null;
		while (true)
		{
			if (bossNotDead && !baroness.pauseScrolling)
			{
				float waitTime = spacing / speed;
				if (leadTime > waitTime)
				{
					leadTime -= waitTime;
					yield return null;
				}
				else
				{
					if (leadTime > 0f)
					{
						waitTime -= leadTime;
						leadTime = 0f;
						yield return null;
					}
					yield return CupheadTime.WaitForSeconds(this, waitTime);
				}
				float maxP = totalWeight;
				if (lastSpawned != null)
				{
					maxP -= lastSpawned.weight;
					yield return null;
				}
				float p = UnityEngine.Random.Range(0f, maxP);
				float cumulativeWeight = 0f;
				ScrollingSpriteInfo toSpawn = lastSpawned;
				ScrollingSpriteInfo[] array2 = spritePrefabs;
				foreach (ScrollingSpriteInfo scrollingSpriteInfo2 in array2)
				{
					toSpawn = scrollingSpriteInfo2;
					if (scrollingSpriteInfo2 != lastSpawned)
					{
						cumulativeWeight += scrollingSpriteInfo2.weight;
						if (cumulativeWeight >= p)
						{
							break;
						}
					}
				}
				SpriteRenderer sprite = UnityEngine.Object.Instantiate(toSpawn.sprite);
				GameObject obj = sprite.gameObject;
				float x = -1280f - leadTime * speed + sprite.bounds.size.x / 2f;
				obj.transform.position = new Vector2(x, spawnY);
				obj.transform.SetParent(base.transform, false);
				sprite.sortingOrder = sortingOrder;
				OneTimeScrollingSprite scrollingSprite = obj.AddComponent<OneTimeScrollingSprite>();
				scrollingSprite.speed = speed;
				spacing = minSpacing + MathUtils.ExpRandom(averageSpacing - minSpacing) - sprite.bounds.size.x;
				OnSpawn(obj);
				lastSpawned = toSpawn;
				currentClones.Add(scrollingSprite);
				yield return null;
			}
			yield return null;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Loop_Move`** -> clip `anim_level_baroness_blue_jawbreaker_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 6 cuadros: jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003, jawbreak_sm_blue_0001, jawbreak_sm_blue_0002, jawbreak_sm_blue_0003

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Open_Loop`** -> clip `anim_level_baroness_castle_open_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 24 cuadros: baroness_castle_open_loop_0001 .. baroness_castle_open_loop_bottom_0003
- **Estado `Castle_Transition_6_Loop`** -> clip `anim_level_baroness_castle_transition_6` (0.2500s, loop=True, fps=24, speed=1)
  - Eventos: 0.2083s `TransitionCounter`
  - Sprites: 36 cuadros: baroness_castle_phase2_0003 .. baroness_castle_idle_wall_0002
- **Estado `Castle_Open_Eyes_Loop 0`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012
- **Estado `Castle_Open_Eyes_Loop`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012

### Controller `animator_level_baroness_the_baroness`
- **Estado `Baroness_Mad_Loop`** -> clip `anim_level_baroness_baroness_mad_loop` (0.3333s, loop=True, fps=24, speed=1)
  - Eventos: 0.2500s `PopUpCounter`
  - Sprites: 8 cuadros: baroness_mad_0011 .. baroness_mad_0012
- **Estado `Baroness_To_Idle_2_Loop`** -> clip `anim_level_baroness_baroness_to_idle_2` (0.5000s, loop=True, fps=12, speed=1)
  - Eventos: 0.4167s `TransformCounter`
  - Sprites: 12 cuadros: baroness_idle_0014 .. baroness_idle_0015
- **Estado `Baroness_Transition_2_Loop`** -> clip `anim_level_baroness_baroness_transition_2` (0.2500s, loop=True, fps=12, speed=1)
  - Eventos: 0.1667s `TransformCounter`
  - Sprites: 6 cuadros: baroness_phase2_0007, baroness_phase2_0008, baroness_phase2_0009, baroness_phase2_0007, baroness_phase2_0008, baroness_phase2_0009

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Tuck_Loop`** -> clip `anim_level_baroness_waffle_tuck_loop` (0.0833s, loop=True, fps=24, speed=1)
  - Sprites: 4 cuadros: waffle_tuck_0011, waffle_tuck_0012, waffle_tuck_0011, waffle_tuck_0012
