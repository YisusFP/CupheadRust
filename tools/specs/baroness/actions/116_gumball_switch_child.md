# Accion 116: `BaronessLevelGumball.switch_child_cr`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 109, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `switch_child_cr`

## Codigo C# exacto
```csharp
	private IEnumerator switch_child_cr()
	{
		yield return CupheadTime.WaitForSeconds(this, 3f);
		legs.GetComponent<SpriteRenderer>().sortingLayerName = SpriteLayer.Background.ToString();
		lid.GetComponent<SpriteRenderer>().sortingLayerName = SpriteLayer.Background.ToString();
		lid.GetComponent<SpriteRenderer>().sortingOrder = 252;
		legs.GetComponent<SpriteRenderer>().sortingOrder = 251;
	}
```
