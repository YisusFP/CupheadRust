# Accion 127: `BaronessLevelGumballProjectile.Create`

- **Archivo C#:** `BaronessLevelGumballProjectile.cs` (linea 15, base `AbstractProjectile`)
- **Metodos incluidos:** `Create`

## Codigo C# exacto
```csharp
	public BaronessLevelGumballProjectile Create(Vector2 pos, Vector2 velocity, float gravity)
	{
		BaronessLevelGumballProjectile baronessLevelGumballProjectile = base.Create() as BaronessLevelGumballProjectile;
		baronessLevelGumballProjectile.velocity = velocity;
		baronessLevelGumballProjectile.transform.position = pos;
		baronessLevelGumballProjectile.gravity = gravity;
		return baronessLevelGumballProjectile;
	}
```
