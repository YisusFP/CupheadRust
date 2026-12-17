# Accion 01: `BaronessLevel.PickMiniBosses`

- **Archivo C#:** `BaronessLevel.cs` (linea 171, base `Level`)
- **Metodos incluidos:** `PickMiniBosses`, `pickminibosses_cr`

## Codigo C# exacto
```csharp
	public void PickMiniBosses()
	{
		StartCoroutine(pickminibosses_cr());
	}

	private IEnumerator pickminibosses_cr()
	{
		LevelProperties.Baroness.Open p = properties.CurrentState.open;
		string[] pattern = p.miniBossString.GetRandom().Split(',');
		int randIndex = 0;
		List<string> tempList = new List<string>(pattern);
		PICKED_BOSSES = new List<string>();
		for (int i = 0; i < p.miniBossAmount; i++)
		{
			randIndex = Random.Range(0, tempList.ToArray().Length);
			PICKED_BOSSES.Add(tempList[randIndex]);
			tempList.Remove(tempList[randIndex]);
		}
		SetUpTimeline();
		yield return null;
	}
```
