# Accion 140: `BaronessLevelJawbreaker.stopminis_cr`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 223, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `stopminis_cr`

## Codigo C# exacto
```csharp
	private IEnumerator stopminis_cr()
	{
		StopCoroutine(minisRoutine);
		for (int i = 0; i < prefabsList.Count; i++)
		{
			prefabsList[i].Stop();
			yield return null;
		}
		StartCoroutine(killminis_cr());
	}
```
