# Accion 05: `SlimeLevelLightRay.main_cr`

- **Archivo C#:** `SlimeLevelLightRay.cs` (linea 21, base `AbstractPausableComponent`)
- **Metodos incluidos:** `main_cr`

## Codigo C# exacto
```csharp
	private IEnumerator main_cr()
	{
		bool fadingOut = startVisible;
		SpriteRenderer sprite = GetComponent<SpriteRenderer>();
		if (!startVisible)
		{
			sprite.color = new Color(1f, 1f, 1f, 0f);
		}
		while (true)
		{
			yield return CupheadTime.WaitForSeconds(this, holdTime);
			if (fadingOut)
			{
				float t = 0f;
				while (t < fadeTime)
				{
					sprite.color = new Color(1f, 1f, 1f, 1f - t / fadeTime);
					t += (float)CupheadTime.Delta;
					yield return null;
				}
				sprite.color = new Color(1f, 1f, 1f, 0f);
			}
			else
			{
				float t2 = 0f;
				while (t2 < fadeTime)
				{
					sprite.color = new Color(1f, 1f, 1f, t2 / fadeTime);
					t2 += (float)CupheadTime.Delta;
					yield return null;
				}
				sprite.color = new Color(1f, 1f, 1f, 1f);
			}
			fadingOut = !fadingOut;
		}
	}
```
