modded class ExpansionQuestMenuItemEntry
{
	void UpdateItemAmountDisplay(string displayText)
	{
		m_QuestMenuItemEntryController.ItemAmount = displayText;
		m_QuestMenuItemEntryController.NotifyPropertyChanged("ItemAmount");
	}
}

modded class ExpansionQuestMenu
{
	protected override void OnCompleteButtonClick()
	{
		if (!m_SelectedQuest)
			return;

		StringLocaliser title;
		StringLocaliser text;

		bool isAnyCollectionQuest = false;
		if (m_SelectedQuest.GetObjectives() && m_SelectedQuest.GetObjectives().Count() > 0)
		{
			for (int i = 0; i < m_SelectedQuest.GetObjectives().Count(); i++)
			{
				ExpansionQuestObjectiveConfigBase objective = m_SelectedQuest.GetObjectives()[i];
				if (objective.GetObjectiveType() == ExpansionQuestObjectiveType.COLLECT)
				{
					ExpansionQuestObjectiveCollectionConfig collectionConfig = ExpansionQuestObjectiveCollectionConfig.Cast(objective);
					if (collectionConfig && collectionConfig.NeedAnyCollection())
					{
						isAnyCollectionQuest = true;
						break;
					}
				}
			}
		}

		if (!isAnyCollectionQuest && m_NeedToSelectObjItem && m_SelectedObjectiveItemIndex == -1)
		{
			title = new StringLocaliser("STR_EXPANSION_QUEST_TITLE", m_SelectedQuest.GetTitle());
			text = new StringLocaliser("STR_EXPANSION_QUEST_MENU_ERROR_OBJECTIVEITEM");
			ExpansionNotification(title, text, EXPANSION_NOTIFICATION_ICON_INFO, COLOR_EXPANSION_NOTIFICATION_ERROR).Create();
			return;
		}

		if (m_SelectedQuest.NeedToSelectReward())
		{
			if (m_SelectedReward)
			{
				ExpansionQuestModule.GetModuleInstance().RequestTurnInQuestClient(m_SelectedQuest.GetID(), true, m_SelectedReward, m_SelectedObjectiveItemIndex);
			}
			else
			{
				title = new StringLocaliser("STR_EXPANSION_QUEST_TITLE", m_SelectedQuest.GetTitle());
				text = new StringLocaliser("STR_EXPANSION_QUEST_MENU_ERROR_REWARD");
				ExpansionNotification(title, text, EXPANSION_NOTIFICATION_ICON_INFO, COLOR_EXPANSION_NOTIFICATION_ERROR).Create();
				return;
			}
		}
		else
		{
			ExpansionQuestModule.GetModuleInstance().RequestTurnInQuestClient(m_SelectedQuest.GetID(), false, null, m_SelectedObjectiveItemIndex);
		}

		ButtonsPanel.Show(false);
		CloseMenu();
	}

	protected override void SetObjectiveItems(ExpansionQuestConfig quest, ExpansionQuestState questState)
	{
		string className;
		int amount;

		m_QuestMenuController.ObjectiveItems.Clear();

		array<ref ExpansionQuestObjectiveConfigBase> questObjectives = quest.GetObjectives();
		if (questObjectives && questObjectives.Count() > 0)
		{
			for (int i = 0; i < questObjectives.Count(); i++)
			{
				ExpansionQuestObjectiveConfigBase objective = quest.GetObjectives()[i];
				ExpansionQuestObjectiveData playerObjectiveData;
				int objectiveType = objective.GetObjectiveType();
				int j;

				switch (objectiveType)
				{
					case ExpansionQuestObjectiveType.COLLECT:
					{
						ExpansionQuestObjectiveCollectionConfig collectionDelivery = ExpansionQuestObjectiveCollectionConfig.Cast(objective);
						if (!collectionDelivery.NeedAnyCollection() && !m_NeedToSelectObjItem)
						{
							ObjectivePanel.Show(true);
							m_NeedToSelectObjItem = true;
						}
						else if (collectionDelivery.NeedAnyCollection() && collectionDelivery.GetAnyCollectionsAmount() > 0)
						{
							ObjectivePanel.Show(true);
						}
						else if (collectionDelivery.NeedAnyCollection() && collectionDelivery.GetAnyCollectionsAmount() <= 0)
						{
							ObjectivePanel.Show(true);
							m_NeedToSelectObjItem = true;
						}

						for (j = 0; j < collectionDelivery.GetCollections().Count(); j++)
						{
							ExpansionQuestObjectiveDelivery collection = collectionDelivery.GetCollections()[j];
							int currentCollectionCount = 0;
							className = collection.GetClassName();
							amount = collection.GetAmount();
							ExpansionQuestMenuItemEntry collectionObjectiveEntry = new ExpansionQuestMenuItemEntry(className, amount);

							if (collectionDelivery.NeedAnyCollection() && collectionDelivery.GetAnyCollectionsAmount() > 0)
							{
								if (GetGame().GetPlayer())
								{
									PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
									if (player)
									{
										ExpansionInventoryItemType itemType = player.Expansion_GetInventoryItemType(className);
										if (itemType && itemType.Items.Count() > 0)
										{
											foreach (ItemBase item: itemType.Items)
											{
												if (item)
												{
													currentCollectionCount += item.Expansion_GetStackAmount();
												}
											}
										}
									}
								}
							}
							else
							{
								if (m_CurrentPlayerQuestData)
									playerObjectiveData = m_CurrentPlayerQuestData.GetObjectiveByIndex(i);

								if (playerObjectiveData)
									currentCollectionCount = playerObjectiveData.GetDeliveryCountByIndex(j);
							}

							collectionObjectiveEntry.SetQuestMenu(this);
							collectionObjectiveEntry.SetIsObjectiveItemEntry(true);
							collectionObjectiveEntry.SetObjectiveItemIndex(j);

							if (collectionDelivery.NeedAnyCollection() && collectionDelivery.GetAnyCollectionsAmount() > 0)
							{
								string displayText = currentCollectionCount.ToString() + "/" + amount.ToString();
								collectionObjectiveEntry.UpdateItemAmountDisplay(displayText);
							}

							m_QuestMenuController.ObjectiveItems.Insert(collectionObjectiveEntry);
						}
					}
					break;

					default:
					{
						super.SetObjectiveItems(quest, questState);
						return;
					}
				}
			}
		}
	}
}
