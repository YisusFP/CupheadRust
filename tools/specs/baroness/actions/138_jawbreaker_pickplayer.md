# Accion 138: `BaronessLevelJawbreaker.pickplayer_cr`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 176, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `pickplayer_cr`

## Codigo C# exacto
```csharp
	private IEnumerator pickplayer_cr()
	{
		while (true)
		{
			yield return CupheadTime.WaitForSeconds(this, properties.jawbreakerHomeDuration);
			player = PlayerManager.GetNext();
			yield return null;
		}
	}
```
