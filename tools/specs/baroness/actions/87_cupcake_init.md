# Accion 87: `BaronessLevelCupcake.Init`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 74, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(LevelProperties.Baroness.Cupcake properties, Vector2 pos, float health)
	{
		this.properties = properties;
		base.transform.position = pos;
		this.health = health;
		state = State.Moving;
		StartCoroutine(select_x_speed_cr());
		StartCoroutine(moving_cr());
	}
```
