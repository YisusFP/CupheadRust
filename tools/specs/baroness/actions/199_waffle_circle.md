# Accion 199: `BaronessLevelWaffle.circle_cr`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 203, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `circle_cr`

## Codigo C# exacto
```csharp
	private IEnumerator circle_cr()
	{
		YieldInstruction wait = new WaitForFixedUpdate();
		while (!isDead)
		{
			if (state == State.Move)
			{
				MovePivot();
				PathMovement();
				CheckIfTurn();
			}
			yield return wait;
		}
	}
```
