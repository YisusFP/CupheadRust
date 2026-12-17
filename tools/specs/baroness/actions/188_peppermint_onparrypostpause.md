# Accion 188: `BaronessLevelPeppermint.OnParryPostPause`

- **Archivo C#:** `BaronessLevelPeppermint.cs` (linea 86, base `ParrySwitch`)
- **Metodos incluidos:** `OnParryPostPause`

## Codigo C# exacto
```csharp
	public override void OnParryPostPause(AbstractPlayerController player)
	{
		base.OnParryPostPause(player);
		base.IsParryable = false;
		StartCoroutine(peppermintParryCooldown_cr());
	}
```
