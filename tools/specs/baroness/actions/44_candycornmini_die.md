# Accion 44: `BaronessLevelCandyCornMini.Die`

- **Archivo C#:** `BaronessLevelCandyCornMini.cs` (linea 94, base `AbstractProjectile`)
- **Metodos incluidos:** `Die`

## Codigo C# exacto
```csharp
	protected override void Die()
	{
		base.Die();
		state = State.Unspawned;
		StopAllCoroutines();
		Object.Destroy(base.gameObject);
	}
```
