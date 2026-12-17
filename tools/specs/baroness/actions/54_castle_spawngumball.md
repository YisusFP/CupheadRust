# Accion 54: `BaronessLevelCastle.SpawnGumball`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 371, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `SpawnGumball`

## Codigo C# exacto
```csharp
	private void SpawnGumball()
	{
		Vector3 position = emergePoint.position;
		position.y = emergePoint.position.y + 100f;
		emergePoint.position = position;
		BaronessLevelGumball baronessLevelGumball = UnityEngine.Object.Instantiate(gumballPrefab);
		LevelProperties.Baroness.Gumball gumball = base.properties.CurrentState.gumball;
		baronessLevelGumball.Init(gumball, emergePoint.position, gumball.HP);
		CURRENT_MINI_BOSS = baronessLevelGumball;
		CURRENT_MINI_BOSS.bossId = BossPossibility.Gumball;
		setWaitTime = 1f;
		emergePoint.position = originalEmergePos;
	}
```
