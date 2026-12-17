# Accion 163: `BaronessLevelJellybeans.KillJelly`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 55, base `AbstractProjectile`)
- **Metodos incluidos:** `KillJelly`

## Codigo C# exacto
```csharp
	private void KillJelly()
	{
		GetComponent<Collider2D>().enabled = false;
		Die();
	}
```
