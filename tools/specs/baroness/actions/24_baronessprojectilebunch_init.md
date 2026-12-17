# Accion 24: `BaronessLevelBaronessProjectileBunch.Init`

- **Archivo C#:** `BaronessLevelBaronessProjectileBunch.cs` (linea 16, base `AbstractProjectile`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(Vector2 pos, float velocity, float pointAt, LevelProperties.Baroness.BaronessVonBonbon properties, BaronessLevelCastle parent)
	{
		base.transform.position = pos;
		this.properties = properties;
		this.pointAt = MathUtils.AngleToDirection(pointAt);
		this.velocity = velocity;
		this.parent = parent;
		this.parent.OnDeathEvent += KillProjectileBunch;
	}
```
