# Accion 172: `BaronessLevelJellybeans.timer_cr`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 201, base `AbstractProjectile`)
- **Metodos incluidos:** `timer_cr`

## Codigo C# exacto
```csharp
	private IEnumerator timer_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, properties.afterJumpDuration);
	}
```
