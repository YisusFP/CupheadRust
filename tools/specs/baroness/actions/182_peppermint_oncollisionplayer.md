# Accion 182: `BaronessLevelPeppermint.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelPeppermint.cs` (linea 16, base `ParrySwitch`)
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
