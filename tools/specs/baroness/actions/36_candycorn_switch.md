# Accion 36: `BaronessLevelCandyCorn.switch_cr`

- **Archivo C#:** `BaronessLevelCandyCorn.cs` (linea 230, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `switch_cr`

## Codigo C# exacto
```csharp
	private IEnumerator switch_cr()
	{
		string[] pattern = properties.changeLevelString.GetRandom().Split(',');
		if (firstTime)
		{
			firstIndex = Random.Range(0, pattern.Length);
			firstTime = false;
		}
		if (pattern[firstIndex][0] == 'Y')
		{
			moveY = true;
			justSwitchedMiddle = true;
		}
		else if (pattern[firstIndex][0] == 'N')
		{
			moveY = false;
			justSwitchedMiddle = true;
		}
		if (firstIndex < pattern.Length - 1)
		{
			firstIndex++;
		}
		else
		{
			firstIndex = 0;
		}
		yield return null;
	}
```
