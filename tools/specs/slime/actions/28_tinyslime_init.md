# Accion 28: `SlimeLevelTinySlime.Init`

- **Archivo C#:** `SlimeLevelTinySlime.cs` (linea 24, base `AbstractCollidableObject`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(Vector3 pos, LevelProperties.Slime.Tombstone properties, bool goingRight, SlimeLevelTombstone parent)
	{
		base.transform.position = pos;
		this.properties = properties;
		this.goingRight = goingRight;
		this.parent = parent;
		SlimeLevelTombstone slimeLevelTombstone = this.parent;
		slimeLevelTombstone.onDeath = (Action)Delegate.Combine(slimeLevelTombstone.onDeath, new Action(Death));
		if (goingRight)
		{
			base.transform.SetScale(0f - base.transform.localScale.x, 1f, 1f);
		}
		else
		{
			base.transform.SetScale(base.transform.localScale.x, 1f, 1f);
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_big_slime`
- **Estado `Init`** -> clip `None` (speed=1)
