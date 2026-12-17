# Accion 17: `BaronessLevelBaroness.SoundVoiceEffort`

- **Archivo C#:** `BaronessLevelBaroness.cs` (linea 121, base `AbstractCollidableObject`)
- **Metodos incluidos:** `SoundVoiceEffort`
- **AudioManager:** `level_baroness_voice_effort`
- **Parametros/Clips referenciados en C#:** `level_baroness_voice_effort`

## Codigo C# exacto
```csharp
	private void SoundVoiceEffort()
	{
		AudioManager.Play("level_baroness_voice_effort");
		emitAudioFromObject.Add("level_baroness_voice_effort");
	}
```
