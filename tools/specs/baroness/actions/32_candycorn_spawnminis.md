# Accion 32: `BaronessLevelCandyCorn.spawnMinis_cr`

- **Archivo C#:** `BaronessLevelCandyCorn.cs` (linea 131, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `spawnMinis_cr`

## Codigo C# exacto
```csharp
	private IEnumerator spawnMinis_cr()
	{
		targetPos = base.transform;
		Transform targetPos2 = targetPos;
		SpriteRenderer thisRenderer = base.gameObject.GetComponent<SpriteRenderer>();
		while (true)
		{
			if (base.animator.GetCurrentAnimatorStateInfo(0).IsName("Turn_A") || base.animator.GetCurrentAnimatorStateInfo(0).IsName("Turn_B"))
			{
				BaronessLevelCandyCornMini miniCandyCorn = Object.Instantiate(miniCandyPrefab);
				miniCandyCorn.Init(base.transform.position, properties.miniCornMovementSpeed, properties.miniCornHP);
				targetPos2 = miniCandyCorn.transform;
				SpriteRenderer r = miniCandyCorn.GetComponent<SpriteRenderer>();
				r.sortingLayerName = thisRenderer.sortingLayerName;
				r.sortingOrder = thisRenderer.sortingOrder - 1;
				yield return CupheadTime.WaitForSeconds(this, properties.miniCornSpawnDelay);
			}
			else
			{
				yield return null;
			}
		}
	}
```
