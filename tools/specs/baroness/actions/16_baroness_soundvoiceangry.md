# Accion 16: `BaronessLevelBaroness.SoundVoiceAngry`

- **Archivo C#:** `BaronessLevelBaroness.cs` (linea 115, base `AbstractCollidableObject`)
- **Metodos incluidos:** `SoundVoiceAngry`
- **AudioManager:** `level_baroness_voice_angry`
- **Parametros/Clips referenciados en C#:** `level_baroness_voice_angry`

## Codigo C# exacto
```csharp
	private void SoundVoiceAngry()
	{
		AudioManager.Play("level_baroness_voice_angry");
		emitAudioFromObject.Add("level_baroness_voice_angry");
	}
```
