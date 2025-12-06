modded class ExpansionQuestObjectiveCollectionConfig
{
	int AnyCollectionsAmount = 0;

	int GetAnyCollectionsAmount()
	{
		return AnyCollectionsAmount;
	}

	void SetAnyCollectionsAmount(int amount)
	{
		AnyCollectionsAmount = amount;
	}
};

modded class ExpansionQuestObjectiveCollectionEvent
{
	override bool IsCompleted()
	{
		if (IsAnyCollectionObjective())
		{
			return CheckAnyCollectionCompletion();
		}
		return super.IsCompleted();
	}

	override void UpdateDeliveryData()
	{
		if (IsAnyCollectionObjective())
		{
			UpdateAnyCollectionDeliveryData();
			return;
		}
		super.UpdateDeliveryData();
	}

	override bool OnTurnIn(string playerUID, int selectedObjItemIndex = -1)
	{
		if (IsAnyCollectionObjective())
		{
			return OnAnyCollectionTurnIn(playerUID);
		}
		return super.OnTurnIn(playerUID, selectedObjItemIndex);
	}

	bool IsAnyCollectionObjective()
	{
		if (!m_DeliveryConfig)
			return false;

		ExpansionQuestObjectiveCollectionConfig collectionConfig = ExpansionQuestObjectiveCollectionConfig.Cast(m_DeliveryConfig);
		if (!collectionConfig)
			return false;

		// Must have NeedAnyCollection enabled AND AnyCollectionsAmount set
		if (!collectionConfig.NeedAnyCollection())
			return false;

		int anyCollectionsAmount = GetAnyCollectionsAmount();
		if (anyCollectionsAmount > 0)
		{
			return true;
		}
		return false;
	}

	int GetAnyCollectionsAmount()
	{
		if (!m_DeliveryConfig)
			return 0;

		ExpansionQuestObjectiveCollectionConfig collectionConfig = ExpansionQuestObjectiveCollectionConfig.Cast(m_DeliveryConfig);
		if (collectionConfig)
		{
			return collectionConfig.GetAnyCollectionsAmount();
		}

		return 0;
	}

	bool CheckAnyCollectionCompletion()
	{
		if (!m_Quest || !m_Quest.GetPlayer())
			return false;

		int anyCollectionsAmount = GetAnyCollectionsAmount();
		if (anyCollectionsAmount <= 0)
			return false;

		int totalCollected = 0;
		array<ref ExpansionQuestObjectiveDelivery> collections = m_DeliveryConfig.GetCollections();

		foreach (ExpansionQuestObjectiveDelivery collection: collections)
		{
			string className = collection.GetClassName();
			ExpansionInventoryItemType itemType = m_Quest.GetPlayer().Expansion_GetInventoryItemType(className);
			if (itemType && itemType.Items.Count() > 0)
			{
				foreach (ItemBase item: itemType.Items)
				{
					if (item)
					{
						int stackAmount = item.Expansion_GetStackAmount();
						totalCollected += stackAmount;
					}
				}
			}
		}

		bool isComplete = totalCollected >= anyCollectionsAmount;
		return isComplete;
	}

	void UpdateAnyCollectionDeliveryData()
	{
		m_DeliveryData.Clear();
		m_ObjectiveItemsCount = 0;

		int anyCollectionsAmount = GetAnyCollectionsAmount();
		if (anyCollectionsAmount <= 0)
		{
			return;
		}

		int totalCollected = 0;
		array<ref ExpansionQuestObjectiveDelivery> collections = m_DeliveryConfig.GetCollections();

		for (int i = 0; i < collections.Count(); i++)
		{
			ExpansionQuestObjectiveDelivery collection = collections[i];
			string className = collection.GetClassName();
			ExpansionInventoryItemType itemType = m_Quest.GetPlayer().Expansion_GetInventoryItemType(className);
			int itemCount = 0;
			if (itemType && itemType.Items.Count() > 0)
			{
				foreach (ItemBase item: itemType.Items)
				{
					if (item)
					{
						int stackAmount = item.Expansion_GetStackAmount();
						itemCount += stackAmount;
						totalCollected += stackAmount;
					}
				}
			}

			ExpansionQuestDeliveryObjectiveData deliveryData = new ExpansionQuestDeliveryObjectiveData();
			deliveryData.SetFromDelivery(i, itemCount);
			m_DeliveryData.Insert(deliveryData);
		}

		m_ObjectiveItemsCount = totalCollected;
	}

	bool OnAnyCollectionTurnIn(string playerUID)
	{
		if (!m_Quest || !m_Quest.GetPlayer())
			return false;

		int anyCollectionsAmount = GetAnyCollectionsAmount();
		if (anyCollectionsAmount <= 0)
			return false;

		PlayerBase player = PlayerBase.GetPlayerByUID(playerUID);
		if (!player)
			return false;

		array<ref ExpansionQuestObjectiveDelivery> collections = m_DeliveryConfig.GetCollections();
		int totalRemoved = 0;
		int remainingToRemove = anyCollectionsAmount;

		// Process items from all collections, removing until we reach the required amount
		// Collect all valid items first, then process them
		array<ref ExpansionQuestObjectiveItem> itemsToProcess = new array<ref ExpansionQuestObjectiveItem>();
		
		foreach (ExpansionQuestObjectiveDelivery collection: collections)
		{
			string className = collection.GetClassName();
			ExpansionInventoryItemType itemType = player.Expansion_GetInventoryItemType(className);

			if (itemType && itemType.Items.Count() > 0)
			{
				foreach (ItemBase item: itemType.Items)
				{
					if (!item)
						continue;

					// Use CanAddItem instead of CanAddObjectiveItem to avoid filtering out valid items
					// For "any collection" with custom amount, we want to use any valid items
					if (!CanAddItem(item))
						continue;

					// Don't use items that are already quest items for other quests
					if (item.Expansion_IsQuestItem() && item.Expansion_GetQuestID() != m_Quest.GetQuestConfig().GetID())
						continue;

					ExpansionQuestObjectiveItem objItem = new ExpansionQuestObjectiveItem(item);
					itemsToProcess.Insert(objItem);
				}
			}
		}

		// Now process items until we reach the required amount
		foreach (ExpansionQuestObjectiveItem questItem: itemsToProcess)
		{
			if (remainingToRemove <= 0)
				break;

			ItemBase itemToProcess = questItem.GetItem();
			if (!itemToProcess)
				continue;

			int stackAmount = itemToProcess.Expansion_GetStackAmount();
			
			if (stackAmount <= remainingToRemove)
			{
				questItem.SetRemaining(0);
				totalRemoved += stackAmount;
				remainingToRemove -= stackAmount;
			}
			else
			{
				int remaining = stackAmount - remainingToRemove;
				questItem.SetRemaining(remaining);
				totalRemoved += remainingToRemove;
				remainingToRemove = 0;
			}
			
			questItem.DestroyItem();
		}

		if (totalRemoved >= anyCollectionsAmount)
		{
			if (m_DeliveryConfig.AddItemsToNearbyMarketZone())
			{
				AddItemsToMarketZone(playerUID);
			}
			return true;
		}
		else
		{
			return false;
		}
	}
}
