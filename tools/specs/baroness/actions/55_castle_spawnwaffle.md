# Accion 55: `BaronessLevelCastle.SpawnWaffle`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 385, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `SpawnWaffle`

## Codigo C# exacto
```csharp
	private void SpawnWaffle()
	{
		BaronessLevelWaffle baronessLevelWaffle = UnityEngine.Object.Instantiate(wafflePrefab);
		LevelProperties.Baroness.Waffle waffle = base.properties.CurrentState.waffle;
		baronessLevelWaffle.Init(waffle, emergePoint.position, pivotPoint, waffle.movementSpeed, waffle.HP);
		CURRENT_MINI_BOSS = baronessLevelWaffle;
		CURRENT_MINI_BOSS.bossId = BossPossibility.Waffle;
		setWaitTime = 1f;
	}
```
