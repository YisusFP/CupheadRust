# Accion 99: `BaronessLevelCupcake.splash_cr`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 252, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `splash_cr`
- **Parametros/Clips referenciados en C#:** `SplashType`

## Codigo C# exacto
```csharp
	private IEnumerator splash_cr(bool onLeft, float posX)
	{
		float originalOffset = ((!onLeft) ? (0f - properties.splashOriginalOffset) : properties.splashOriginalOffset);
		float offset = ((!onLeft) ? (0f - properties.splashOffset) : properties.splashOffset);
		float delay = 0.4f;
		int value = 0;
		for (int i = 0; i < 3; i++)
		{
			if (onLeft)
			{
				value = i;
			}
			else
			{
				switch (i)
				{
				case 0:
					value = 2;
					break;
				case 1:
					value = 0;
					break;
				default:
					value = 1;
					break;
				}
			}
			Effect splash = splashPrefab.Create(new Vector2(posX + originalOffset + offset * (float)i, Level.Current.Ground));
			float scale = ((!onLeft) ? splash.transform.localScale.x : (0f - splash.transform.localScale.x));
			splash.animator.SetInteger("SplashType", value);
			splash.transform.SetScale(scale);
			yield return CupheadTime.WaitForSeconds(this, delay);
		}
	}
```
