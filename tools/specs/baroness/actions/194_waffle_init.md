# Accion 194: `BaronessLevelWaffle.Init`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 120, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(LevelProperties.Baroness.Waffle properties, Vector2 pos, Transform pivot, float speed, float health)
	{
		this.properties = properties;
		this.speed = speed;
		this.health = health;
		base.transform.position = pos;
		pivotPoint = pivot;
		state = State.Enter;
		StartCoroutine(enter_cr());
		StartCoroutine(switchLayer_cr());
	}
```
