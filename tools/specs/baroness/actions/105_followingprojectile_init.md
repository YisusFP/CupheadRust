# Accion 105: `BaronessLevelFollowingProjectile.Init`

- **Archivo C#:** `BaronessLevelFollowingProjectile.cs` (linea 24, base `AbstractProjectile`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(Vector2 pos, Vector3 target, LevelProperties.Baroness.BaronessVonBonbon properties, AbstractPlayerController player, BaronessLevelCastle parent)
	{
		base.transform.position = pos;
		this.properties = properties;
		this.target = target;
		this.player = player;
		this.parent = parent;
		this.parent.OnDeathEvent += KillProjectile;
	}
```
