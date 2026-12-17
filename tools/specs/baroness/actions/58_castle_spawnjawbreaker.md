# Accion 58: `BaronessLevelCastle.SpawnJawbreaker`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 420, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `SpawnJawbreaker`

## Codigo C# exacto
```csharp
	private void SpawnJawbreaker()
	{
		AbstractPlayerController next = PlayerManager.GetNext();
		BaronessLevelJawbreaker baronessLevelJawbreaker = UnityEngine.Object.Instantiate(jawBreakerPrefab);
		LevelProperties.Baroness.Jawbreaker jawbreaker = base.properties.CurrentState.jawbreaker;
		baronessLevelJawbreaker.Init(jawbreaker, next, new Vector3(emergePoint.position.x, emergePoint.position.y + 10f), jawbreaker.jawbreakerHomingRotation, jawbreaker.jawbreakerHomingHP);
		CURRENT_MINI_BOSS = baronessLevelJawbreaker;
		CURRENT_MINI_BOSS.bossId = BossPossibility.Jawbreaker;
		setWaitTime = 3f;
		for (int i = 0; i < jawbreaker.jawbreakerMinis; i++)
		{
			setWaitTime += 0.5f;
		}
	}
```
