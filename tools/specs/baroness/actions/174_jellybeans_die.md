# Accion 174: `BaronessLevelJellybeans.Die`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 214, base `AbstractProjectile`)
- **Metodos incluidos:** `Die`

## Codigo C# exacto
```csharp
	protected override void Die()
	{
		base.Die();
		StopAllCoroutines();
		GetComponent<SpriteRenderer>().enabled = false;
	}
```
