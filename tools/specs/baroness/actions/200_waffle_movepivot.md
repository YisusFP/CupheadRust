# Accion 200: `BaronessLevelWaffle.MovePivot`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 218, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `MovePivot`

## Codigo C# exacto
```csharp
	private void MovePivot()
	{
		Vector3 position = pivotPoint.transform.position;
		float pivotPointMoveAmount = properties.pivotPointMoveAmount;
		if (pivotMovingLeft)
		{
			position.x = Mathf.MoveTowards(pivotPoint.transform.position.x, originalPivotPos.x - pivotPointMoveAmount, properties.XAxisSpeed * CupheadTime.FixedDelta * hitPauseCoefficient());
			pivotMovingLeft = ((pivotPoint.transform.position.x != originalPivotPos.x - pivotPointMoveAmount) ? true : false);
		}
		else
		{
			position.x = Mathf.MoveTowards(pivotPoint.transform.position.x, originalPivotPos.x + pivotPointMoveAmount, properties.XAxisSpeed * CupheadTime.FixedDelta * hitPauseCoefficient());
			pivotMovingLeft = ((pivotPoint.transform.position.x == originalPivotPos.x + pivotPointMoveAmount) ? true : false);
		}
		pivotPoint.transform.position = position;
	}
```
