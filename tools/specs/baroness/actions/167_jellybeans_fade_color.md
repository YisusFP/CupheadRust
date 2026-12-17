# Accion 167: `BaronessLevelJellybeans.fade_color_cr`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 95, base `AbstractProjectile`)
- **Metodos incluidos:** `fade_color_cr`

## Codigo C# exacto
```csharp
	private IEnumerator fade_color_cr()
	{
		Color endColor = GetComponent<SpriteRenderer>().color;
		float fadeTime = 0.2f;
		float t = 0f;
		Color start = new Color(0f, 0f, 0f, 1f);
		while (t < fadeTime)
		{
			GetComponent<SpriteRenderer>().color = Color.Lerp(start, endColor, t / fadeTime);
			t += (float)CupheadTime.Delta;
			yield return null;
		}
		GetComponent<SpriteRenderer>().color = endColor;
		yield return null;
	}
```
