# Accion 177: `BaronessLevelMiniBossBase.fade_color_cr`

- **Archivo C#:** `BaronessLevelMiniBossBase.cs` (linea 77, base `AbstractCollidableObject`)
- **Metodos incluidos:** `fade_color_cr`

## Codigo C# exacto
```csharp
	protected virtual IEnumerator fade_color_cr()
	{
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
