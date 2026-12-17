# Accion 34: `BaronessLevelCandyCorn.MoveAlongY`

- **Archivo C#:** `BaronessLevelCandyCorn.cs` (linea 201, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `MoveAlongY`

## Codigo C# exacto
```csharp
	private void MoveAlongY()
	{
		float num = 125f;
		if (!isTop)
		{
			if (base.transform.position.y < 360f - num)
			{
				base.transform.position += base.transform.up * (speed * CupheadTime.FixedDelta * hitPauseCoefficient());
				return;
			}
			isTop = true;
			moveY = false;
		}
		else if (base.transform.position.y > bottomPoint)
		{
			base.transform.position -= base.transform.up * (speed * CupheadTime.FixedDelta * hitPauseCoefficient());
		}
		else
		{
			isTop = false;
			moveY = false;
		}
	}
```
