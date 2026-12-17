# Accion 141: `BaronessLevelJawbreaker.killminis_cr`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 234, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `killminis_cr`

## Codigo C# exacto
```csharp
	private IEnumerator killminis_cr()
	{
		prefabsList.Reverse();
		for (int i = 0; i < prefabsList.Count; i++)
		{
			prefabsList[i].StartDying();
			yield return CupheadTime.WaitForSeconds(this, 0.8f);
		}
	}
```
