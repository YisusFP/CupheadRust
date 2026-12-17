# Accion 57: `BaronessLevelCastle.SpawnCupcake`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 405, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `SpawnCupcake`

## Codigo C# exacto
```csharp
	private void SpawnCupcake()
	{
		Vector3 position = emergePoint.position;
		position.y = emergePoint.position.y;
		position.x = emergePoint.position.x + 200f;
		emergePoint.position = position;
		BaronessLevelCupcake baronessLevelCupcake = UnityEngine.Object.Instantiate(cupcakePrefab);
		LevelProperties.Baroness.Cupcake cupcake = base.properties.CurrentState.cupcake;
		baronessLevelCupcake.Init(cupcake, emergePoint.position, cupcake.HP);
		CURRENT_MINI_BOSS = baronessLevelCupcake;
		CURRENT_MINI_BOSS.bossId = BossPossibility.Cupcake;
		setWaitTime = 1f;
		emergePoint.position = originalEmergePos;
	}
```
