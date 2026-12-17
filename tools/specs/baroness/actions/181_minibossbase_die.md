# Accion 181: `BaronessLevelMiniBossBase.Die`

- **Archivo C#:** `BaronessLevelMiniBossBase.cs` (linea 112, base `AbstractCollidableObject`)
- **Metodos incluidos:** `Die`

## Codigo C# exacto
```csharp
	protected virtual void Die()
	{
		EndExplosions();
		StopAllCoroutines();
		if (GetComponent<Collider2D>() != null)
		{
			GetComponent<Collider2D>().enabled = false;
		}
		UnityEngine.Object.Destroy(base.gameObject);
	}
```
