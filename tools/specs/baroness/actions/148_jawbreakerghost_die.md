# Accion 148: `BaronessLevelJawbreakerGhost.Die`

- **Archivo C#:** `BaronessLevelJawbreakerGhost.cs` (linea 46, base `AbstractCollidableObject`)
- **Metodos incluidos:** `Die`

## Codigo C# exacto
```csharp
	private void Die()
	{
		StopAllCoroutines();
		Object.Destroy(base.gameObject);
	}
```
