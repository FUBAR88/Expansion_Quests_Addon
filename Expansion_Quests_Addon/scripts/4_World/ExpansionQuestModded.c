modded class ExpansionQuest
{
	override protected bool CreateObjective(int index, int objectiveType, int objectiveID)
	{
		bool result = super.CreateObjective(index, objectiveType, objectiveID);

		if (objectiveType == 4)
		{
			ExpansionQuestObjectiveCollectionConfig collectionConfig = m_QuestModule.GetCollectionObjectiveConfigByID(objectiveID);
			if (collectionConfig && collectionConfig.NeedAnyCollection() && collectionConfig.GetAnyCollectionsAmount() > 0)
			{
			}
		}

		return result;
	}

	override protected Object Spawn(ExpansionQuestRewardConfig item, PlayerBase player, EntityAI parent, vector position, vector orientation, out int remainingAmount)
	{
		Object obj = super.Spawn(item, player, parent, position, orientation, remainingAmount);
		
		// If QuestID is 0, unmark the item as a quest item so it can be sold/traded
		int questID = item.GetQuestID();
		if (questID == 0)
		{
			ItemBase itemIB;
			if (Class.CastTo(itemIB, obj))
			{
				// Unmark as quest item if it was marked
				if (itemIB.Expansion_IsQuestItem())
				{
					itemIB.Expansion_SetQuestID(-1);
					itemIB.Expansion_SetIsQuestGiver(false);
				}
			}
		}
		
		return obj;
	}
}
