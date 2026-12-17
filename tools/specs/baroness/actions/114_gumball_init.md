# Accion 114: `BaronessLevelGumball.Init`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 81, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(LevelProperties.Baroness.Gumball properties, Vector2 pos, float health)
	{
		this.properties = properties;
		this.health = health;
		base.transform.position = pos;
		offTime = properties.gumballAttackDurationOffRange;
		StartCoroutine(leaving_castle_cr());
		StartCoroutine(switch_child_cr());
		StartCoroutine(gumball_off_timer_cr());
		StartCoroutine(move_cr());
	}
```
