# Accion 49: `BaronessLevelCastle.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 255, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `OnCollisionPlayer`

## Codigo C# exacto
```csharp
	protected override void OnCollisionPlayer(GameObject hit, CollisionPhase phase)
	{
		base.OnCollisionPlayer(hit, phase);
		if (phase != CollisionPhase.Exit)
		{
			damageDealer.DealDamage(hit);
		}
	}
```
