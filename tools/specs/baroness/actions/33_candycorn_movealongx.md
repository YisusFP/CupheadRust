# Accion 33: `BaronessLevelCandyCorn.MoveAlongX`

- **Archivo C#:** `BaronessLevelCandyCorn.cs` (linea 155, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `MoveAlongX`

## Codigo C# exacto
```csharp
	private void MoveAlongX()
	{
		float num = 50f;
		float num2 = 10f;
		Vector3 vector = new Vector3(properties.centerPosition, 0f, 0f);
		Vector3 vector2 = vector - base.transform.position;
		if (movingLeft)
		{
			if (base.transform.position.x > -640f + num)
			{
				base.transform.position -= base.transform.right * (speed * CupheadTime.FixedDelta * hitPauseCoefficient());
				if (vector2.x < num2 && vector2.x > 0f - num2 && !justSwitchedMiddle)
				{
					checkIfSwitch();
				}
			}
			else
			{
				moveY = true;
				justSwitchedMiddle = false;
				movingLeft = false;
			}
		}
		else
		{
			if (movingLeft)
			{
				return;
			}
			if (base.transform.position.x < (float)Level.Current.Right - num)
			{
				base.transform.position += base.transform.right * (speed * CupheadTime.FixedDelta * hitPauseCoefficient());
				if (vector2.x < num2 && vector2.x > 0f - num2 && !justSwitchedMiddle)
				{
					checkIfSwitch();
				}
			}
			else
			{
				moveY = true;
				justSwitchedMiddle = false;
				movingLeft = true;
			}
		}
	}
```
