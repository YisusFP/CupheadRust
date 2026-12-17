# Accion 63: `BaronessLevelCastle.SpawnJellyBeans`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 521, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `SpawnJellyBeans`, `spawnJellybeans_cr`

## Codigo C# exacto
```csharp
	private void SpawnJellyBeans(BaronessLevelJellybeans prefab)
	{
		Vector3 position = emergePoint.position;
		emergePoint.position = position;
		position.y = emergePoint.position.y - 20f;
		LevelProperties.Baroness.Jellybeans jellybeans = base.properties.CurrentState.jellybeans;
		prefab.Create(base.properties.CurrentState.jellybeans, position, jellybeans.movementSpeed, jellybeans.HP);
		emergePoint.position = originalEmergePos;
	}

	private IEnumerator spawnJellybeans_cr()
	{
		LevelProperties.Baroness.Jellybeans p = base.properties.CurrentState.jellybeans;
		string[] typePattern = p.typeArray.GetRandom().Split(',');
		float change = 0f;
		while (state != State.ChaseIntro)
		{
			for (int i = 0; i < typePattern.Length; i++)
			{
				BaronessLevelJellybeans toSpawn = null;
				float beanSpawnDelay = p.spawnDelay.RandomFloat();
				if (typePattern[i][0] == 'R')
				{
					toSpawn = greenJellyPrefab;
				}
				else if (typePattern[i][0] == 'P')
				{
					toSpawn = pinkJellyPrefab;
				}
				if ((CURRENT_MINI_BOSS != null && state == State.Idle) || state == State.EasyFinal)
				{
					SpawnJellyBeans(toSpawn);
					yield return CupheadTime.WaitForSeconds(this, beanSpawnDelay - change);
				}
				else
				{
					yield return null;
				}
				if (jellyChangeDelay)
				{
					change += beanSpawnDelay - beanSpawnDelay * (1f - p.spawnDelayChangePercentage / 100f);
					jellyChangeDelay = false;
				}
			}
		}
	}
```
