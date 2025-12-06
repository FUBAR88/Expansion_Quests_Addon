class CfgPatches
{
	class Expansion_Quests_Addon
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DayZExpansion_Quests_Scripts"};
	};
};
class CfgMods
{
	class Expansion_Quests_Addon
	{
		dir = "Expansion_Quests_Addon";
		picture = "";
		action = "";
		hideName = 1;
		hidePicture = 1;
		name = "Expansion_Quests_Addon";
		credits = "";
		author = "";
		authorID = "0";
		version = "1.1";
		extra = 0;
		type = "mod";
		dependencies[] = {"Game","World","Mission"};
		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = {"Expansion_Quests_Addon/scripts/3_Game"};
			};
			class worldScriptModule
			{
				value = "";
				files[] = {"Expansion_Quests_Addon/scripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"Expansion_Quests_Addon/scripts/5_Mission"};
			};
		};
	};
};
class CfgVehicles{};
