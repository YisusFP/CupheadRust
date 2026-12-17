# Accion 204: `BaronessLevelWaffle.check_attack_cr`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 284, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `check_attack_cr`

## Codigo C# exacto
```csharp
	private IEnumerator check_attack_cr()
	{
		if (!isDead)
		{
			yield return CupheadTime.WaitForSeconds(this, properties.attackDelayRange.RandomFloat());
			StartCoroutine(attack_cr());
			state = State.Attack;
			while (state == State.Attack)
			{
				yield return null;
			}
		}
	}
```
