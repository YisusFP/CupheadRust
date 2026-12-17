# Accion 17: `SlimeLevelSlime.PunchTurn`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 404, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `PunchTurn`
- **Parametros/Clips referenciados en C#:** `Continue`

## Codigo C# exacto
```csharp
	private void PunchTurn()
	{
		base.animator.SetTrigger("Continue");
		facingDirection = ((facingDirection == Direction.Left) ? Direction.Right : Direction.Left);
		base.transform.SetScale((facingDirection != Direction.Right) ? 1 : (-1));
	}
```
