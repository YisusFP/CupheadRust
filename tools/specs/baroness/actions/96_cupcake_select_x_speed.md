# Accion 96: `BaronessLevelCupcake.select_x_speed_cr`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 223, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `select_x_speed_cr`

## Codigo C# exacto
```csharp
	private IEnumerator select_x_speed_cr()
	{
		string[] pattern = properties.XSpeedString[0].Split(',');
		Parser.FloatTryParse(pattern[patternIndex], out changeXSpeed);
		if (patternIndex < pattern.Length - 1)
		{
			patternIndex++;
		}
		else
		{
			patternIndex = 0;
		}
		yield return null;
	}
```
