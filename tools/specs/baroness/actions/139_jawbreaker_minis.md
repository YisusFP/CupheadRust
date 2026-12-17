# Accion 139: `BaronessLevelJawbreaker.minis_cr`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 194, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `minis_cr`

## Codigo C# exacto
```csharp
	private IEnumerator minis_cr()
	{
		targetPos = followPoint;
		Transform targetPos2 = targetPos;
		prefabsList = new List<BaronessLevelJawbreakerMini>();
		float spawnTime = properties.jawbreakerMiniSpace / properties.jawbreakerHomingSpeed;
		for (int i = 0; i < properties.jawbreakerMinis; i++)
		{
			if (i % 2 == 0)
			{
				yield return CupheadTime.WaitForSeconds(this, spawnTime);
				BaronessLevelJawbreakerMini blueminijawbreakers = Object.Instantiate(miniBluePrefab);
				blueminijawbreakers.Init(properties, spawnPos, targetPos, rotationSpeed);
				targetPos2 = blueminijawbreakers.transform;
				prefabsList.Add(blueminijawbreakers);
			}
			else if (i % 2 == 1)
			{
				yield return CupheadTime.WaitForSeconds(this, spawnTime);
				BaronessLevelJawbreakerMini redminijawbreakers = Object.Instantiate(miniRedPrefab);
				redminijawbreakers.Init(properties, spawnPos, targetPos2, rotationSpeed);
				targetPos = redminijawbreakers.transform;
				prefabsList.Add(redminijawbreakers);
			}
			yield return null;
		}
		yield return null;
	}
```
