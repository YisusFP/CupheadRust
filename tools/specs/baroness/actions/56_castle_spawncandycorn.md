# Accion 56: `BaronessLevelCastle.SpawnCandyCorn`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 395, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `SpawnCandyCorn`

## Codigo C# exacto
```csharp
	private void SpawnCandyCorn()
	{
		BaronessLevelCandyCorn baronessLevelCandyCorn = UnityEngine.Object.Instantiate(candyCornPrefab);
		LevelProperties.Baroness.CandyCorn candyCorn = base.properties.CurrentState.candyCorn;
		baronessLevelCandyCorn.Init(candyCorn, new Vector3(emergePoint.position.x, emergePoint.position.y + 40f), candyCorn.movementSpeed, candyCorn.HP);
		CURRENT_MINI_BOSS = baronessLevelCandyCorn;
		CURRENT_MINI_BOSS.bossId = BossPossibility.CandyCorn;
		setWaitTime = 1f;
	}
```
