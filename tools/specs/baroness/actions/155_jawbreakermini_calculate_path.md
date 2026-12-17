# Accion 155: `BaronessLevelJawbreakerMini.calculate_path_cr`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 169, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `calculate_path_cr`

## Codigo C# exacto
```csharp
	private IEnumerator calculate_path_cr()
	{
		while (true)
		{
			for (int i = 0; i < positionsInList; i++)
			{
				if (!Mathf.Approximately(CupheadTime.Delta, 0f))
				{
					bigPath.Add(targetPosition.transform.position);
				}
				yield return new WaitForFixedUpdate();
			}
		}
	}
```
