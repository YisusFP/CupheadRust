# Accion 110: `BaronessLevelForegroundChange.start_phase2_cr`

- **Archivo C#:** `BaronessLevelForegroundChange.cs` (linea 59, base `AbstractPausableComponent`)
- **Metodos incluidos:** `start_phase2_cr`

## Codigo C# exacto
```csharp
	private IEnumerator start_phase2_cr()
	{
		for (int i = 0; i < sprites.Length; i++)
		{
			sprites[i].speed = 0f;
		}
		foreach (OneTimeScrollingSprite currentClone in currentClones)
		{
			if (currentClone != null)
			{
				currentClone.GetComponent<OneTimeScrollingSprite>().speed = 0f;
			}
		}
		while (baroness.state != BaronessLevelCastle.State.Chase)
		{
			yield return null;
		}
		StartLoop();
		while (true)
		{
			if (!baroness.pauseScrolling)
			{
				for (int j = 0; j < sprites.Length; j++)
				{
					sprites[j].speed = speed;
				}
				foreach (OneTimeScrollingSprite currentClone2 in currentClones)
				{
					if (currentClone2 != null)
					{
						currentClone2.GetComponent<OneTimeScrollingSprite>().speed = speed;
					}
				}
			}
			else
			{
				for (int k = 0; k < sprites.Length; k++)
				{
					sprites[k].speed = 0f;
				}
				foreach (OneTimeScrollingSprite currentClone3 in currentClones)
				{
					if (currentClone3 != null)
					{
						currentClone3.GetComponent<OneTimeScrollingSprite>().speed = 0f;
					}
				}
			}
			yield return null;
		}
	}
```
