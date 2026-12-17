# Accion 184: `BaronessLevelPeppermint.fade_color_cr`

- **Archivo C#:** `BaronessLevelPeppermint.cs` (linea 42, base `ParrySwitch`)
- **Metodos incluidos:** `fade_color_cr`

## Codigo C# exacto
```csharp
	protected virtual IEnumerator fade_color_cr()
	{
		float fadeTime = 0.7f;
		float t = 0f;
		while (t < fadeTime)
		{
			GetComponent<SpriteRenderer>().color = new Color(t / fadeTime, t / fadeTime, t / fadeTime, 1f);
			t += (float)CupheadTime.Delta;
			yield return null;
		}
		GetComponent<SpriteRenderer>().color = new Color(1f, 1f, 1f, 1f);
		yield return null;
	}
```
