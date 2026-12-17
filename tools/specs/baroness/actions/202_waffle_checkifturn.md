# Accion 202: `BaronessLevelWaffle.CheckIfTurn`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 244, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `CheckIfTurn`

## Codigo C# exacto
```csharp
	private void CheckIfTurn()
	{
		if (!check)
		{
			return;
		}
		if (base.transform.position.y < pivotPoint.position.y)
		{
			if (!onBottom)
			{
				StartCoroutine(turn_cr());
				check = false;
			}
			onBottom = true;
		}
		else
		{
			if (onBottom)
			{
				StartCoroutine(turn_cr());
				check = false;
			}
			onBottom = false;
		}
	}
```
