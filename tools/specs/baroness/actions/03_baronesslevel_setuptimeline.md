# Accion 03: `BaronessLevel.SetUpTimeline`

- **Archivo C#:** `BaronessLevel.cs` (linea 210, base `Level`)
- **Metodos incluidos:** `SetUpTimeline`

## Codigo C# exacto
```csharp
	private void SetUpTimeline()
	{
		properties.OnBossDamaged -= base.timeline.DealDamage;
		base.timeline = new Timeline();
		base.timeline.health = 0f;
		List<float> list = new List<float>();
		for (int i = 0; i < PICKED_BOSSES.Count; i++)
		{
			switch (PICKED_BOSSES[i])
			{
			case "1":
				base.timeline.health += properties.CurrentState.gumball.HP;
				list.Add(properties.CurrentState.gumball.HP);
				break;
			case "2":
				base.timeline.health += properties.CurrentState.waffle.HP;
				list.Add(properties.CurrentState.waffle.HP);
				break;
			case "3":
				base.timeline.health += properties.CurrentState.candyCorn.HP;
				list.Add(properties.CurrentState.candyCorn.HP);
				break;
			case "4":
				base.timeline.health += properties.CurrentState.cupcake.HP;
				list.Add(properties.CurrentState.cupcake.HP);
				break;
			case "5":
				base.timeline.health += properties.CurrentState.jawbreaker.jawbreakerHomingHP;
				list.Add(properties.CurrentState.jawbreaker.jawbreakerHomingHP);
				break;
			}
		}
		base.timeline.health += properties.CurrentHealth;
		for (int j = 0; j < PICKED_BOSSES.Count; j++)
		{
			base.timeline.AddEventAtHealth(PICKED_BOSSES[j], base.timeline.GetHealthOfLastEvent() + (int)list[j]);
		}
		properties.OnBossDamaged += base.timeline.DealDamage;
		castle.StartIntro();
		StartCoroutine(update_current_boss_cr());
	}
```
