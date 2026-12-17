# Accion 137: `BaronessLevelJawbreaker.Init`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 161, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `Init`

## Codigo C# exacto
```csharp
	public void Init(LevelProperties.Baroness.Jawbreaker properties, AbstractPlayerController player, Vector2 pos, float rotationSpeed, float health)
	{
		aim = new GameObject("Aim").transform;
		aim.SetParent(base.transform);
		aim.ResetLocalTransforms();
		this.properties = properties;
		this.player = player;
		this.rotationSpeed = rotationSpeed;
		this.health = health;
		base.transform.position = pos;
		spawnPos = base.transform.position;
		StartCoroutine(pickplayer_cr());
		minisRoutine = StartCoroutine(minis_cr());
	}
```
