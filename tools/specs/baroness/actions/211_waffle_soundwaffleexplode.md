# Accion 211: `BaronessLevelWaffle.SoundWaffleExplode`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 453, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `SoundWaffleExplode`
- **AudioManager:** `level_baroness_waffle_explode`
- **Parametros/Clips referenciados en C#:** `level_baroness_waffle_explode`

## Codigo C# exacto
```csharp
	private void SoundWaffleExplode()
	{
		AudioManager.Play("level_baroness_waffle_explode");
		emitAudioFromObject.Add("level_baroness_waffle_explode");
	}
```
