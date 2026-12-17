# Accion 187: `BaronessLevelPeppermint.OnParryPrePause`

- **Archivo C#:** `BaronessLevelPeppermint.cs` (linea 80, base `ParrySwitch`)
- **Metodos incluidos:** `OnParryPrePause`

## Codigo C# exacto
```csharp
	public override void OnParryPrePause(AbstractPlayerController player)
	{
		base.OnParryPrePause(player);
		player.stats.ParryOneQuarter();
	}
```
