# Accion 146: `BaronessLevelJawbreaker.SoundJawbreakerDeath`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 278, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `SoundJawbreakerDeath`
- **AudioManager:** `level_baroness_large_jawbreaker_death`, `level_baroness_large_jawbreaker_mouth`
- **Parametros/Clips referenciados en C#:** `level_baroness_large_jawbreaker_death`

## Codigo C# exacto
```csharp
	private void SoundJawbreakerDeath()
	{
		AudioManager.Stop("level_baroness_large_jawbreaker_mouth");
		AudioManager.Play("level_baroness_large_jawbreaker_death");
	}
```
