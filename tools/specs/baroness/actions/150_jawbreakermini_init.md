# Accion 150: `BaronessLevelJawbreakerMini.Init`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 76, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(LevelProperties.Baroness.Jawbreaker properties, Vector2 pos, Transform targetPos, float rotationSpeed)
	{
		this.properties = properties;
		this.rotationSpeed = rotationSpeed;
		base.transform.position = pos;
		targetPosition = targetPos;
		state = State.Spawned;
		StartCoroutine(blink_cr());
		StartCoroutine(calculate_path_cr());
		StartCoroutine(move_cr());
	}
```
