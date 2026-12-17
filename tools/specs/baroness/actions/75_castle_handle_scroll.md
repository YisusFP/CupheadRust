# Accion 75: `BaronessLevelCastle.handle_scroll_cr`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 728, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `handle_scroll_cr`

## Codigo C# exacto
```csharp
	private IEnumerator handle_scroll_cr()
	{
		scrollForce = new LevelPlayerMotor.VelocityManager.Force(LevelPlayerMotor.VelocityManager.Force.Type.Ground, 190f);
		while (true)
		{
			foreach (LevelPlayerController allPlayer in PlayerManager.GetAllPlayers())
			{
				if (!(allPlayer == null))
				{
					if (distToGround < 200f && activateForce)
					{
						allPlayer.motor.AddForce(scrollForce);
					}
					else
					{
						allPlayer.motor.RemoveForce(scrollForce);
					}
				}
			}
			yield return null;
		}
	}
```
