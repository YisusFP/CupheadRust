# Accion 161: `BaronessLevelJawbreakerMini.KillMini`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 224, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `KillMini`

## Codigo C# exacto
```csharp
	private void KillMini()
	{
		state = State.Unspawned;
		Collider2D component = GetComponent<Collider2D>();
		component.enabled = false;
		StopAllCoroutines();
		Object.Destroy(base.gameObject);
	}
```
