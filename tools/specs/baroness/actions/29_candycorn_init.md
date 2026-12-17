# Accion 29: `BaronessLevelCandyCorn.Init`

- **Archivo C#:** `BaronessLevelCandyCorn.cs` (linea 63, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(LevelProperties.Baroness.CandyCorn properties, Vector2 pos, float speed, float health)
	{
		this.properties = properties;
		this.speed = speed;
		this.health = health;
		base.transform.position = pos;
		bottomPoint = pos.y;
		isTop = false;
		movingLeft = true;
		if (this.properties.spawnMinis)
		{
			StartCoroutine(spawnMinis_cr());
		}
		StartCoroutine(switchLayer_cr());
	}
```
