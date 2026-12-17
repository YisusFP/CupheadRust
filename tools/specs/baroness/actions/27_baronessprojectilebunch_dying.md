# Accion 27: `BaronessLevelBaronessProjectileBunch.Dying`

- **Archivo C#:** `BaronessLevelBaronessProjectileBunch.cs` (linea 72, base `AbstractProjectile`)
- **Metodos incluidos:** `Dying`

## Codigo C# exacto
```csharp
	private void Dying()
	{
		if (GetComponent<SpriteRenderer>() != null)
		{
			GetComponent<SpriteRenderer>().enabled = false;
		}
		base.Die();
	}
```
