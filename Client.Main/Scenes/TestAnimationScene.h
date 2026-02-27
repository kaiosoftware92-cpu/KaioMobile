#pragma once

#include <string>
#include <vector>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
class SelectOptionControl;
class OptionPickerControl;
class LabelButton;
class VehicleDefinition;

using namespace Client::Main::Controls::UI;
using namespace Client::Main::Controls::UI::Game;
using namespace Client::Main::Controls::UI::Game::Inventory;
using namespace Client::Main::Core::Utilities;
using namespace Client::Main::Models;
using namespace Client::Main::Objects::Vehicle;
using namespace Client::Main::Worlds;
using namespace Microsoft::Extensions::Logging;
using namespace Microsoft::Xna::Framework;
using namespace MUnique::OpenMU::Network::Packets;


private:
namespace *Client;

class TestAnimationScene : public BaseScene
{
private:
	enum class TestAnimationUiState
	{
		Loading,
		EditCharacter,
		TestAction
	};

private:
	enum class ItemType
	{
		Normal,
		Excellent,
		Ancient
	};
	// Fields
private:
	TestAnimationUiState _uiState = TestAnimationUiState::Loading;
	TestAnimationUiState getUiState() const;
	void setUiState(TestAnimationUiState value);


	static constexpr int TOTAL_PLAYER_ACTION_COUNT = 285;
	int wing = 0;
public:
	int getWing() const;
	void setWing(int value);

private:
	int leftHand = 0;
public:
	int getLeftHand() const;
	void setLeftHand(int value);
private:
	int rightHand = 0;
public:
	int getRightHand() const;
	void setRightHand(int value);
private:
	int pet = 0;
public:
	int getPet() const;
	void setPet(int value);
private:
	int armorSet = 0;
public:
	int getArmorSet() const;
	void setArmorSet(int value);

private:
	int itemLevel = 13;
	ItemType itemType = ItemType::Excellent;

	// CONTROLS
	SelectWorld *_selectWorld;
	SelectCharacter::CharacterSelectionController *_characterController;

	ILogger<TestAnimationScene*> *const _logger;
	LoadingScreenControl *_loadingScreen;
	// DIALOGS


	SelectOptionControl *const _selectWingOptionControl;

	SelectOptionControl *const _selectArmorOptionControl;
	SelectOptionControl *const _selectLeftHandOptionControl;
	SelectOptionControl *const _selectRightHandOptionControl;
	SelectOptionControl *const _selectCharacterClassOptionControl;
	SelectOptionControl *const _selectPetOptionControl;
	SelectOptionControl *const _selectVehicleOptionControl;
	SelectOptionControl *const _selectItemLevelOptionControl;
	SelectOptionControl *const _selectItemTypeOptionControl;
	OptionPickerControl *const _selectAnimationOptionControl;
	LabelButton *const _testAnimationButton;
	LabelButton *const _appearanceConfigButton;

	std::vector<SelectOptionControl*> getOptionPickers() const;

	bool _initialLoadComplete = false;

	std::vector<KeyValuePair<std::wstring, int>*> CharacterClasses;
	std::vector<ItemDefinition*> Wings;
	std::vector<ItemDefinition*> Armors;
	std::vector<ItemDefinition*> Weapons;
	std::vector<VehicleDefinition*> Vehicles;
	std::vector<KeyValuePair<std::wstring, int>*> Actions;

//C# TO C++ CONVERTER TODO TASK: The following line could not be converted:
	private (string Name, PlayerClass Class, ushort Level, AppearanceConfig Appearance)? character
	{
		get;
	}

	// Constructors
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public TestAnimationScene()
//	{
//
//		_logger = MuGame.AppLoggerFactory.CreateLogger<TestAnimationScene>();
//
//		CharacterClasses = new List<KeyValuePair<string, int>>([new(PlayerClass.DarkWizard.ToString(), (int)PlayerClass.DarkWizard), new(PlayerClass.SoulMaster.ToString(), (int)PlayerClass.SoulMaster), new(PlayerClass.GrandMaster.ToString(), (int)PlayerClass.GrandMaster), new(PlayerClass.SoulWizard.ToString(), (int)PlayerClass.SoulWizard), new(PlayerClass.DarkKnight.ToString(), (int)PlayerClass.DarkKnight), new(PlayerClass.BladeKnight.ToString(), (int)PlayerClass.BladeKnight), new(PlayerClass.BladeMaster.ToString(), (int)PlayerClass.BladeMaster), new(PlayerClass.DragonKnight.ToString(), (int)PlayerClass.DragonKnight), new(PlayerClass.FairyElf.ToString(), (int)PlayerClass.FairyElf), new(PlayerClass.MuseElf.ToString(), (int)PlayerClass.MuseElf), new(PlayerClass.HighElf.ToString(), (int)PlayerClass.HighElf), new(PlayerClass.NobleElf.ToString(), (int)PlayerClass.NobleElf), new(PlayerClass.MagicGladiator.ToString(), (int)PlayerClass.MagicGladiator), new(PlayerClass.DuelMaster.ToString(), (int)PlayerClass.DuelMaster), new(PlayerClass.MagicKnight.ToString(), (int)PlayerClass.MagicKnight), new(PlayerClass.DarkLord.ToString(), (int)PlayerClass.DarkLord), new(PlayerClass.LordEmperor.ToString(), (int)PlayerClass.LordEmperor), new(PlayerClass.EmpireLord.ToString(), (int)PlayerClass.EmpireLord), new(PlayerClass.Summoner.ToString(), (int)PlayerClass.Summoner), new(PlayerClass.BloodySummoner.ToString(), (int)PlayerClass.BloodySummoner), new(PlayerClass.DimensionMaster.ToString(), (int)PlayerClass.DimensionMaster), new(PlayerClass.DimensionSummoner.ToString(), (int)PlayerClass.DimensionSummoner), new(PlayerClass.RageFighter.ToString(), (int)PlayerClass.RageFighter), new(PlayerClass.FistMaster.ToString(), (int)PlayerClass.FistMaster), new(PlayerClass.FistBlazer.ToString(), (int)PlayerClass.FistBlazer), new(PlayerClass.GlowLancer.ToString(), (int)PlayerClass.GlowLancer), new(PlayerClass.MirageLancer.ToString(), (int)PlayerClass.MirageLancer), new(PlayerClass.ShiningLancer.ToString(), (int)PlayerClass.ShiningLancer), new(PlayerClass.RuneMage.ToString(), (int)PlayerClass.RuneMage), new(PlayerClass.RuneSpellMaster.ToString(), (int)PlayerClass.RuneSpellMaster), new(PlayerClass.GradRuneMaster.ToString(), (int)PlayerClass.GradRuneMaster), new(PlayerClass.MajesticRuneWizard.ToString(), (int)PlayerClass.MajesticRuneWizard), new(PlayerClass.Slayer.ToString(), (int)PlayerClass.Slayer), new(PlayerClass.RoyalSlayer.ToString(), (int)PlayerClass.RoyalSlayer), new(PlayerClass.MasterSlayer.ToString(), (int)PlayerClass.MasterSlayer), new(PlayerClass.Slaughterer.ToString(), (int)PlayerClass.Slaughterer), new(PlayerClass.GunCrusher.ToString(), (int)PlayerClass.GunCrusher), new(PlayerClass.GunBreaker.ToString(), (int)PlayerClass.GunBreaker), new(PlayerClass.MasterGunBreaker.ToString(), (int)PlayerClass.MasterGunBreaker), new(PlayerClass.HeistGunCrasher.ToString(), (int)PlayerClass.HeistGunCrasher), new(PlayerClass.WhiteWizard.ToString(), (int)PlayerClass.WhiteWizard), new(PlayerClass.LightMaster.ToString(), (int)PlayerClass.LightMaster), new(PlayerClass.ShineWizard.ToString(), (int)PlayerClass.ShineWizard), new(PlayerClass.ShineMaster.ToString(), (int)PlayerClass.ShineMaster), new(PlayerClass.Mage.ToString(), (int)PlayerClass.Mage), new(PlayerClass.WoMage.ToString(), (int)PlayerClass.WoMage), new(PlayerClass.ArchMage.ToString(), (int)PlayerClass.ArchMage), new(PlayerClass.MysticMage.ToString(), (int)PlayerClass.MysticMage), new(PlayerClass.IllusionKnight.ToString(), (int)PlayerClass.IllusionKnight), new(PlayerClass.MirageKnight.ToString(), (int)PlayerClass.MirageKnight), new(PlayerClass.IllusionMaster.ToString(), (int)PlayerClass.IllusionMaster), new(PlayerClass.MysticKnight.ToString(), (int)PlayerClass.MysticKnight), new(PlayerClass.Alchemist.ToString(), (int)PlayerClass.Alchemist), new(PlayerClass.AlchemicMaster.ToString(), (int)PlayerClass.AlchemicMaster), new(PlayerClass.AlchemicForce.ToString(), (int)PlayerClass.AlchemicForce), new(PlayerClass.Creator.ToString(), (int)PlayerClass.Creator),]);
//		Armors = ItemDatabase.GetArmors();
//		Weapons = ItemDatabase.GetWeapons();
//		Wings = ItemDatabase.GetWings();
//		Vehicles = [new VehicleDefinition { Id = -1, Name = "Unset"}, ..VehicleDatabase.VehicleList.Values.ToList()];
//
//		_loadingScreen = new LoadingScreenControl { Visible = true, Message = "Loading Scene" };
//		Controls.Add(_loadingScreen);
//
//		Controls.Add(_selectCharacterClassOptionControl = new SelectOptionControl() { Text = "Select Class", Placeholder = "Select Class", X = 10 + 5, Y = 10});
//		_selectCharacterClassOptionControl.ValueChanged += HandleChangeCharacterClass;
//		_selectCharacterClassOptionControl.OptionPickerVisibleChanged += HandleChangeCharacterClassOptionPickerVisible;
//		_selectCharacterClassOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//		Controls.Add(_selectArmorOptionControl = new SelectOptionControl() { Text = "Select Armor", Placeholder = "Select Armor", X = 180 + 30 + 10 + 5, Y = 10});
//		_selectArmorOptionControl.ValueChanged += HandleChangeArmorSet;
//		_selectArmorOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//		Controls.Add(_selectLeftHandOptionControl = new SelectOptionControl() { Text = "Select Weapon Left", Placeholder = "Select Weapon Left", X = (180 + 30) * 2 + 10 + 5, Y = 10});
//		_selectLeftHandOptionControl.ValueChanged += HandleChangeLeftHand;
//		_selectLeftHandOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//		Controls.Add(_selectRightHandOptionControl = new SelectOptionControl() { Text = "Select Weapon Right", Placeholder = "Select Weapon Right", X = (180 + 30) * 3 + 10 + 5, Y = 10});
//		_selectRightHandOptionControl.ValueChanged += HandleChangeRightHand;
//		_selectRightHandOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//		Controls.Add(_selectWingOptionControl = new SelectOptionControl() { Text = "Select Wing", Placeholder = "Select Wing", X = (180 + 30) * 4 + 10 + 5, Y = 10});
//		_selectWingOptionControl.ValueChanged += HandleChangeWing;
//		_selectWingOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//		Controls.Add(_selectPetOptionControl = new SelectOptionControl() { Text = "Select Pet", Placeholder = "Select Pet", X = (180 + 30) * 5 + 10 + 5, Y = 10});
//		_selectPetOptionControl.ValueChanged += HandleChangePet;
//		_selectPetOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//		Controls.Add(_selectVehicleOptionControl = new SelectOptionControl() { Text = "Select Vehicle", Placeholder = "Select Vehicle", ButtonAlign = ControlAlign.Top, Y = 10 + 29 + 10, X = 15});
//		_selectVehicleOptionControl.ValueChanged += HandleChangeVehicle;
//		_selectVehicleOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//		Controls.Add(_selectItemLevelOptionControl = new SelectOptionControl() { Text = "Item Level", Placeholder = "Select Level", X = (180 + 30) * 1 + 10 + 5, Y = 10 + 29 + 10});
//		_selectItemLevelOptionControl.ValueChanged += HandleChangeItemLevel;
//		_selectItemLevelOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//		Controls.Add(_selectItemTypeOptionControl = new SelectOptionControl() { Text = "Item Type", Placeholder = "Select Type", X = (180 + 30) * 2 + 10 + 5, Y = 10 + 29 + 10});
//		_selectItemTypeOptionControl.ValueChanged += HandleChangeItemType;
//		_selectItemTypeOptionControl.OptionPickerVisibleChanged += HandleOptionPickerVisibleChanged;
//
//
//		Controls.Add(_appearanceConfigButton = new LabelButton { Label = new LabelControl { Text = "Appearance Config", X = 8, Align = ControlAlign.VerticalCenter}, Align = ControlAlign.Bottom, Margin = new Margin { Bottom = 10 }, X = 25});
//		_appearanceConfigButton.Click += HandleGoToAppearanceConfigButtonClick;
//
//		Controls.Add(_testAnimationButton = new LabelButton { Label = new LabelControl { Text = "Test Actions", X = 8, Align = ControlAlign.VerticalCenter}, Align = ControlAlign.Bottom, Margin = new Margin { Bottom = 10 }, X = 180 + 25 + 30});
//		_testAnimationButton.Click += HandleGoToTestAnimationButtonClick;
//		Controls.Add(_selectAnimationOptionControl = new OptionPickerControl { Align = ControlAlign.Right, Options = new(), ItemsVisible = 21});
//		_selectAnimationOptionControl.ListItemWidth = 320;
//		_selectAnimationOptionControl.ValueChanged += HandleChangeAnimation;
//
//		Actions = new List<KeyValuePair<string, int>>(TOTAL_PLAYER_ACTION_COUNT);
//		Actions.AddRange(Enumerable.Range(0, TOTAL_PLAYER_ACTION_COUNT).Select(i => new KeyValuePair<string, int>(string.Format("{0}_{1}", i, (PlayerAction)i), i)));
//
//		_selectItemLevelOptionControl.Value = new KeyValuePair<string, int>(string.Format("+{0}", itemLevel), itemLevel);
//		_selectItemTypeOptionControl.Value = new KeyValuePair<string, int>(itemType.ToString(), (int)itemType);
//
//		_loadingScreen.BringToFront();
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void RefreshUI()
//	{
//		switch (UiState)
//		{
//			case TestAnimationUiState.Loading:
//				{
//					break;
//				}
//			case TestAnimationUiState.EditCharacter:
//				{
//					if (_loadingScreen != nullptr)
//						_loadingScreen.Visible = false;
//					_selectCharacterClassOptionControl.Options = CharacterClasses.ToList();
//					_selectCharacterClassOptionControl.Visible = true;
//					_selectArmorOptionControl.Options = Armors.Select((p, i) => new KeyValuePair<string, int>(p.Name, i)).ToList();
//					_selectArmorOptionControl.Visible = true;
//					_selectLeftHandOptionControl.Options = Weapons.Select((p, i) => new KeyValuePair<string, int>(p.Name, i)).ToList();
//					_selectLeftHandOptionControl.Visible = true;
//					_selectRightHandOptionControl.Options = Weapons.Select((p, i) => new KeyValuePair<string, int>(p.Name, i)).ToList();
//					_selectRightHandOptionControl.Visible = true;
//					_selectWingOptionControl.Options = Wings.Select((p, i) => new KeyValuePair<string, int>(p.Name, i)).ToList();
//					_selectWingOptionControl.Visible = true;
//					_selectPetOptionControl.Visible = true;
//					_selectVehicleOptionControl.Options = Vehicles.Select((p, i) => new KeyValuePair<string, int>(p.Name, i)).ToList();
//					_selectVehicleOptionControl.Visible = true;
//					_selectItemLevelOptionControl.Options = Enumerable.Range(1, 13).Select(i => new KeyValuePair<string, int>(string.Format("+{0}", i), i)).ToList();
//					_selectItemLevelOptionControl.Visible = true;
//					_selectItemTypeOptionControl.Options = new List<KeyValuePair<string, int>> { new("Normal", (int)ItemType.Normal), new("Excellent", (int)ItemType.Excellent), new("Ancient", (int)ItemType.Ancient) };
//					_selectItemTypeOptionControl.Visible = true;
//					_selectAnimationOptionControl.Visible = false;
//					break;
//				}
//			case TestAnimationUiState.TestAction:
//				{
//					if (_loadingScreen != nullptr)
//						_loadingScreen.Visible = false;
//					_selectCharacterClassOptionControl.Visible = false;
//					_selectCharacterClassOptionControl.HideOptionPicker();
//					_selectArmorOptionControl.Visible = false;
//					_selectArmorOptionControl.HideOptionPicker();
//					_selectLeftHandOptionControl.Visible = false;
//					_selectLeftHandOptionControl.HideOptionPicker();
//					_selectRightHandOptionControl.Visible = false;
//					_selectRightHandOptionControl.HideOptionPicker();
//					_selectWingOptionControl.Visible = false;
//					_selectWingOptionControl.HideOptionPicker();
//					_selectPetOptionControl.Visible = false;
//					_selectPetOptionControl.HideOptionPicker();
//					_selectVehicleOptionControl.Visible = false;
//					_selectVehicleOptionControl.HideOptionPicker();
//					_selectItemLevelOptionControl.Visible = false;
//					_selectItemLevelOptionControl.HideOptionPicker();
//					_selectItemTypeOptionControl.Visible = false;
//					_selectItemTypeOptionControl.HideOptionPicker();
//					_selectAnimationOptionControl.Options = Actions.Select((p, i) => new KeyValuePair<string, int>(p.Key, p.Value)).ToList();
//					_selectAnimationOptionControl.Visible = true;
//					break;
//				}
//		}
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void UpdateLoadProgress(string message, float progress)
//	{
//		MuGame.ScheduleOnMainThread(() =>
//		{
//			if (_loadingScreen != nullptr && _loadingScreen.Visible)
//			{
//				_loadingScreen.Message = message;
//				_loadingScreen.Progress = progress;
//			}
//		}
//	   );
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	protected override async Task LoadSceneContentWithProgress(System.Action<string, float> progressCallback)
//	{
//		UpdateLoadProgress("Initializing Character Selection...", 0.0f);
//		_logger.LogInformation(">>> TestAnimationScene LoadSceneContentWithProgress starting...");
//
//		try
//		{
//			UpdateLoadProgress("Creating Select World...", 0.05f);
//			_selectWorld = new SelectWorld();
//			Controls.Add(_selectWorld);
//
//			UpdateLoadProgress("Initializing Select World (Graphics)...", 0.1f);
//			await _selectWorld.Initialize();
//			World = _selectWorld;
//			UpdateLoadProgress("Select World Initialized.", 0.35f);
//			_logger.LogInformation("--- TestAnimationScene: SelectWorld initialized and set.");
//
//			if (_selectWorld.Terrain != nullptr)
//			{
//				_selectWorld.Terrain.AmbientLight = 0.6f;
//			}
//
//			// Create controller
//			_characterController = new SelectCharacter.CharacterSelectionController(MuGame.AppLoggerFactory.CreateLogger<SelectCharacter.CharacterSelectionController>());
//			_selectWorld.SetController(_characterController);
//
//			UiState = TestAnimationUiState.EditCharacter;
//		}
//		catch (Exception ex)
//		{
//			_logger.LogError(ex, "!!! TestAnimationScene: Error during world initialization or character creation.");
//			UpdateLoadProgress("Error loading character selection.", 1.0f);
//		}
//		finally
//		{
//			_initialLoadComplete = true;
//			UpdateLoadProgress("Character Selection Ready.", 1.0f);
//			_logger.LogInformation("<<< TestAnimationScene LoadSceneContentWithProgress finished.");
//		}
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public override void AfterLoad()
//	{
//		base.AfterLoad();
//		_logger.LogInformation("TestAnimationScene.AfterLoad() called.");
//		if (_loadingScreen != nullptr)
//		{
//			MuGame.ScheduleOnMainThread(() =>
//			{
//				if (_loadingScreen != nullptr)
//				{
//					Controls.Remove(_loadingScreen);
//					delete _loadingScreen;
//					_loadingScreen = nullptr;
//					Cursor == nullptr ? nullptr : Cursor.BringToFront();
//					DebugPanel == nullptr ? nullptr : DebugPanel.BringToFront();
//				}
//			}
//		   );
//		}
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	protected override void OnScreenSizeChanged()
//	{
//		base.OnScreenSizeChanged();
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public override async Task Load()
//	{
//		if (Status == GameControlStatus.Initializing)
//		{
//			await LoadSceneContentWithProgress(UpdateLoadProgress);
//		}
//		else
//		{
//			_logger.LogDebug("TestAnimationScene.Load() called outside of InitializeWithProgressReporting flow. Re-routing to progressive load.");
//			await LoadSceneContentWithProgress(UpdateLoadProgress);
//		}
//	}


//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public override void Dispose()
//	{
//		_logger.LogDebug("Disposing TestAnimationScene.");
//		if (_loadingScreen != nullptr)
//		{
//			Controls.Remove(_loadingScreen);
//			delete _loadingScreen;
//			_loadingScreen = nullptr;
//		}
//		base.Dispose();
//	}




//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public override void Update(GameTime gameTime)
//	{
//		if (_loadingScreen != nullptr && _loadingScreen.Visible)
//		{
//			_loadingScreen.Update(gameTime);
//			Cursor == nullptr ? nullptr : Cursor.Update(gameTime);
//			DebugPanel == nullptr ? nullptr : DebugPanel.Update(gameTime);
//			return;
//		}
//		if (!_initialLoadComplete && Status == GameControlStatus.Initializing)
//		{
//			Cursor == nullptr ? nullptr : Cursor.Update(gameTime);
//			DebugPanel == nullptr ? nullptr : DebugPanel.Update(gameTime);
//			return;
//		}
//		base.Update(gameTime);
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public override void Draw(GameTime gameTime)
//	{
//		base.Draw(gameTime);
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void RefreshCharacter()
//	{
//		if (_characterController == nullptr)
//			return;
//
//		if (!character.HasValue)
//		{
//			_ = _characterController.CreateCharactersAsync(new List<(string Name, PlayerClass Class, ushort Level, AppearanceConfig Appearance)>(), _selectWorld, this, _selectWorld.CharacterDisplayPosition, _selectWorld.CharacterDisplayAngle);
//			return;
//		}
//		_ = _characterController.CreateCharactersAsync([character.Value], _selectWorld, this, _selectWorld.CharacterDisplayPosition, _selectWorld.CharacterDisplayAngle);
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void HandleChangeCharacterClass(Object sender, KeyValuePair<string, int> newCharacter)
//	{
//		_selectArmorOptionControl.Value = nullptr;
//
//		// _selectArmorOptionControl.Options = 
//		// Rebuild the class
//		RefreshCharacter();
//
//	}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void HandleChangeCharacterClassOptionPickerVisible(Object sender, bool isShowPicker)
//	{
//		_selectVehicleOptionControl.Visible = !isShowPicker;
//		_selectVehicleOptionControl.HideOptionPicker();
//	}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void HandleOptionPickerVisibleChanged(Object sender, bool isVisible)
//	{
//		if (!isVisible)
//			return;
//		foreach (var picker in OptionPickers)
//		{
//			if (picker == sender)
//				continue;
//			picker.HideOptionPicker();
//		}
//	}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void HandleChangeArmorSet(Object sender, KeyValuePair<string, int> armor)
//	{
//		RefreshCharacter();
//	}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void HandleChangeWing(Object sender, KeyValuePair<string, int> wing)
//	{
//		RefreshCharacter();
//	}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void HandleChangeLeftHand(Object sender, KeyValuePair<string, int> weaponL)
//	{
//		RefreshCharacter();
//	}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void HandleChangeRightHand(Object sender, KeyValuePair<string, int> weaponR)
//	{
//		RefreshCharacter();
//	}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void HandleChangePet(Object sender, KeyValuePair<string, int> newPet)
//	{
//		Pet = newPet.Value;
//	}
//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	public void HandleChangeVehicle(Object sender, KeyValuePair<string, int> newVehicle)
//	{
//		VehicleDefinition vehicle = Vehicles.ElementAt(newVehicle.Value);
//		if (vehicle.Id < 0)
//		{
//			_selectVehicleOptionControl.ClearValue();
//		}
//		RefreshCharacter();
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void HandleGoToTestAnimationButtonClick(Object sender, EventArgs e)
//	{
//		UiState = TestAnimationUiState.TestAction;
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void HandleGoToAppearanceConfigButtonClick(Object sender, EventArgs e)
//	{
//		UiState = TestAnimationUiState.EditCharacter;
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void HandleChangeAnimation(Object sender, System.Nullable<KeyValuePair<string, int>> newAnimation)
//	{
//		if (!newAnimation.HasValue || _characterController == nullptr)
//			return;
//		_characterController.PlayEmoteAnimation((PlayerAction)newAnimation.Value.Value);
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void HandleChangeItemLevel(Object sender, KeyValuePair<string, int> level)
//	{
//		itemLevel = level.Value;
//		RefreshCharacter();
//	}

//C# TO C++ CONVERTER TODO TASK: Local functions are not converted by C# to C++ Converter:
//	private void HandleChangeItemType(Object sender, KeyValuePair<string, int> type)
//	{
//		itemType = (ItemType)type.Value;
//		RefreshCharacter();
//	}

};
