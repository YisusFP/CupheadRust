# Accion 144: `BaronessLevelJawbreaker.reset_sprite_cr`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 263, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `reset_sprite_cr`

## Codigo C# exacto
```csharp
	private IEnumerator reset_sprite_cr()
	{
		while (true)
		{
			sprite.transform.SetEulerAngles(0f, 0f, 0f);
			yield return null;
		}
	}
```
