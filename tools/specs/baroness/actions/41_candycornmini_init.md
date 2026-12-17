# Accion 41: `BaronessLevelCandyCornMini.Init`

- **Archivo C#:** `BaronessLevelCandyCornMini.cs` (linea 49, base `AbstractProjectile`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(Vector2 pos, float speed, float health)
	{
		this.speed = speed;
		base.transform.position = pos;
		this.health = health;
		state = State.Spawned;
	}
```
