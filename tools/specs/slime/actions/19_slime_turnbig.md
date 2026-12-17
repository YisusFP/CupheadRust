# Accion 19: `SlimeLevelSlime.TurnBig`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 416, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `TurnBig`

## Codigo C# exacto
```csharp
	public void TurnBig()
	{
		bigSlime.transform.position = base.transform.position;
		bigSlime.StartJump();
		bigSlime.facingDirection = facingDirection;
		bigSlime.transform.localScale = base.transform.localScale;
		Collider2D[] components = bigSlime.GetComponents<Collider2D>();
		foreach (Collider2D collider2D in components)
		{
			collider2D.enabled = true;
		}
		Object.Destroy(base.gameObject);
	}
```
