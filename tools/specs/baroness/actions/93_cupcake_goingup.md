# Accion 93: `BaronessLevelCupcake.GoingUp`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 159, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `GoingUp`

## Codigo C# exacto
```csharp
	private void GoingUp()
	{
		if (base.transform.position.y < 360f - offset)
		{
			Vector3 position = base.transform.position;
			if (!isGoingRight)
			{
				position.x -= changeXSpeed * CupheadTime.FixedDelta * hitPauseCoefficient();
			}
			else
			{
				position.x += changeXSpeed * CupheadTime.FixedDelta * hitPauseCoefficient();
			}
			position.y += ySpeedUp * CupheadTime.FixedDelta;
			base.transform.position = position;
			BoundaryCheck();
		}
		else
		{
			isGoingDown = true;
		}
	}
```
