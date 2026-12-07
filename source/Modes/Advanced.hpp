// Pop only after the selected row has finished dispatching its click.
class AdvancedOptionGui : public tsl::Gui {
protected:
	bool selectionSaved = false;
public:
	bool handleInput(u64, u64, const HidTouchState&, HidAnalogStickState, HidAnalogStickState) override {
		if (!selectionSaved) return false;
		tsl::goBack(2);
		return true;
	}
};

class SetBuffers : public AdvancedOptionGui {
public:
    SetBuffers() {}

    virtual tsl::elm::Element* createUI() override {
		auto frame = new tsl::elm::OverlayFrame(getStringID(Lang::Id_SetBuffering), " ");

		auto list = new tsl::elm::List();
		if (Shared->expectedSetBuffers == -1 || ((Shared -> Buffers) == 2 || ((Shared -> SetBuffers) == 5))) 
			list->addItem(new tsl::elm::NoteHeader(getStringID(Lang::Id_ItWillBeAppliedOnNextGameBoot), true, {0xF, 0x3, 0x3, 0xF}));
		auto *clickableListItem = new tsl::elm::ListItem2(getStringID(Lang::Id_Double));
		clickableListItem->setClickListener([this](u64 keys) { 
			if ((keys & HidNpadButton_A) && PluginRunning) {
				SetBuffers_save = 2;
				if (Shared->expectedSetBuffers != -1) Shared->expectedSetBuffers = 2;
				saveSettings();
				selectionSaved = true;
				return true;
			}
			return false;
		});
		list->addItem(clickableListItem);

		if ((Shared -> API) == 3) {
			auto *clickableListItemv1 = new tsl::elm::ListItem2(getStringID(Lang::Id_Triple));
			clickableListItemv1->setClickListener([this](u64 keys) { 
				if ((keys & HidNpadButton_A) && PluginRunning) {
					SetBuffers_save = 3;
					if (Shared->expectedSetBuffers != -1) Shared->expectedSetBuffers = 3;
					saveSettings();
					selectionSaved = true;
					return true;
				}
				return false;
			});
			list->addItem(clickableListItemv1);

		}
		else {
			if ((Shared -> Buffers) >= 3 && (Shared -> SetBuffers) != 5) {
				if ((Shared -> SetActiveBuffers) > 0) {
				auto *clickableListItem2 = new tsl::elm::ListItem2(getStringID(Lang::Id_TripleForce));
				clickableListItem2->setClickListener([this](u64 keys) { 
					if ((keys & HidNpadButton_A) && PluginRunning) {
						SetBuffers_save = 3;
						if (Shared->expectedSetBuffers != -1) Shared->expectedSetBuffers = 3;
						saveSettings();
						selectionSaved = true;
						return true;
					}
					return false;
				});
				list->addItem(clickableListItem2);
				}
				else {
					auto *clickableListItem2 = new tsl::elm::ListItem2(getStringID(Lang::Id_Triple));
					clickableListItem2->setClickListener([this](u64 keys) { 
						if ((keys & HidNpadButton_A) && PluginRunning) {
							if ((Shared -> Buffers) == 4) SetBuffers_save = 3;
							else SetBuffers_save = 0;
							if (Shared->expectedSetBuffers != -1) Shared->expectedSetBuffers = 3;
							saveSettings();
							selectionSaved = true;
							return true;
						}
						return false;
					});
					list->addItem(clickableListItem2);
				}
			}
			
			if ((Shared -> Buffers) == 2 || ((Shared -> SetBuffers) == 5)) {
				auto *clickableListItem2 = new tsl::elm::ListItem2(getStringID(Lang::Id_TripleForce));
				clickableListItem2->setClickListener([this](u64 keys) { 
					if ((keys & HidNpadButton_A) && PluginRunning) {
						SetBuffers_save = 5;
						saveSettings();
						selectionSaved = true;
						return true;
					}
					return false;
				});
				list->addItem(clickableListItem2);
			}
			
			if ((Shared -> Buffers) == 4) {
				if ((Shared -> SetActiveBuffers) > 0) {
					auto *clickableListItem3 = new tsl::elm::ListItem2(getStringID(Lang::Id_QuadrupleForce));
					clickableListItem3->setClickListener([this](u64 keys) { 
						if ((keys & HidNpadButton_A) && PluginRunning) {
							SetBuffers_save = 4;
							if (Shared->expectedSetBuffers != -1) Shared->expectedSetBuffers = 4;
							saveSettings();
							selectionSaved = true;
							return true;
						}
						return false;
					});
					list->addItem(clickableListItem3);	
				}
				else {
					auto *clickableListItem3 = new tsl::elm::ListItem2(getStringID(Lang::Id_Quadruple));
					clickableListItem3->setClickListener([this](u64 keys) { 
						if ((keys & HidNpadButton_A) && PluginRunning) {
							SetBuffers_save = 0;
							if (Shared->expectedSetBuffers != -1) Shared->expectedSetBuffers = 4;
							saveSettings();
							selectionSaved = true;
							return true;
						}
						return false;
					});
					list->addItem(clickableListItem3);
				}
			}
		}

		frame->setContent(list);

        return frame;
    }
};

class SyncMode : public AdvancedOptionGui {
public:
    SyncMode() {}

    virtual tsl::elm::Element* createUI() override {
        auto frame = new tsl::elm::OverlayFrame(getStringID(Lang::Id_NVNWindowSyncWait), getStringID(Lang::Id_Mode));

		auto list = new tsl::elm::List();

		auto *clickableListItem = new tsl::elm::ListItem2(getStringID(Lang::Id_Enabled));
		clickableListItem->setClickListener([this](u64 keys) { 
			if ((keys & HidNpadButton_A) && PluginRunning) {
				ZeroSyncMode = getStringID(Lang::Id_On);
				(Shared -> ZeroSync) = 0;
				saveSettings();
				selectionSaved = true;
				return true;
			}
			return false;
		});
		list->addItem(clickableListItem);

		auto *clickableListItem2 = new tsl::elm::ListItem2(getStringID(Lang::Id_SemiEnabled));
		clickableListItem2->setClickListener([this](u64 keys) { 
			if ((keys & HidNpadButton_A) && PluginRunning) {
				ZeroSyncMode = getStringID(Lang::Id_Semi);
				(Shared -> ZeroSync) = 2;
				saveSettings();
				selectionSaved = true;
				return true;
			}
			return false;
		});
		list->addItem(clickableListItem2);

		auto *clickableListItem3 = new tsl::elm::ListItem2(getStringID(Lang::Id_Disabled));
		clickableListItem3->setClickListener([this](u64 keys) { 
			if ((keys & HidNpadButton_A) && PluginRunning) {
				ZeroSyncMode = getStringID(Lang::Id_Off);
				(Shared -> ZeroSync) = 1;
				saveSettings();
				selectionSaved = true;
				return true;
			}
			return false;
		});
		list->addItem(clickableListItem3);
		
        frame->setContent(list);

        return frame;
    }
};

class AdvancedGui : public tsl::Gui {
public:
	
	char progressBar[5];
    AdvancedGui() {
		patchChar[0] = 0;
		progressBar[0] = 0;
		configValid = LOCK::readConfig(configPath);
		if (R_FAILED(configValid)) {
			if (configValid == 0x202) {
				snprintf(lockInvalid, sizeof(lockInvalid), getStringID(Lang::Id_GameConfigFileNotFound), TID, BID);
				size_t appControlDataSize = 0;
				s32 appContentMetaStatusSize = 0;
				lockVersionExpected[0] = 0;
				std::unique_ptr<NsApplicationControlData> appControlData(new (std::nothrow) NsApplicationControlData);
				NsApplicationContentMetaStatus appContentMetaStatus[2];
				uint64_t base_tid = TID & ~0xFFF;
				if (appControlData && R_SUCCEEDED(nsGetApplicationControlData(NsApplicationControlSource::NsApplicationControlSource_Storage, base_tid, appControlData.get(), sizeof(NsApplicationControlData), &appControlDataSize)) 
					&& R_SUCCEEDED(nsListApplicationContentMetaStatus(base_tid, 0, appContentMetaStatus, 2, &appContentMetaStatusSize)) && appContentMetaStatusSize > 0) {
						u32 index = 0;
						if (appContentMetaStatusSize == 2 && appContentMetaStatus[1].meta_type == NcmContentMetaType_Patch) index = 1;
						if (appContentMetaStatus[index].version != 0)
							snprintf(lockVersionExpected, sizeof(lockVersionExpected), "%s | v%d/%d", appControlData->nacp.display_version, appContentMetaStatus[index].version / 65536, appContentMetaStatus[index].version);
						else snprintf(lockVersionExpected, sizeof(lockVersionExpected), "%s | v0", appControlData->nacp.display_version);
				}
			}
			else snprintf(lockInvalid, sizeof(lockInvalid), getStringID(Lang::Id_GameConfigError), configValid);
		}
		else {
			patchValid = !file_exists(patchPath);
			if (R_FAILED(patchValid)) {
				if (!FileDownloaded) {
					if (R_SUCCEEDED(configValid)) {
						snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_PatchFileDoesntExistMakeIt));
					}
					else snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_PatchFileDoesntExist));
				}
				else {
					snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_NewConfigDownloadedSuccessfully));
				}
			}
			else snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_PatchFileExists));
		}
		switch((Shared -> ZeroSync)) {
			case 0:
				ZeroSyncMode = getStringID(Lang::Id_On);
				break;
			case 1:
				ZeroSyncMode = getStringID(Lang::Id_Off);
				break;
			case 2:
				ZeroSyncMode = getStringID(Lang::Id_Semi);
		}
	}

	size_t base_height = 134;

    virtual tsl::elm::Element* createUI() override {
        auto frame = new tsl::elm::OverlayFrame("FPSLocker", getStringID(Lang::Id_AdvancedSettings));

		auto list = new tsl::elm::List();

		if ((Shared -> API)) {
			switch((Shared -> API)) {
				case 1: {
					list->addItem(new tsl::elm::CategoryHeader(getStringID(Lang::Id_GPUAPIInterfaceNVN), false));
					
					list->addItem(new tsl::elm::CustomDrawer([this](tsl::gfx::Renderer *renderer, s32 x, s32 y, s32 w, s32 h) {
						
						renderer->drawString(nvnBuffers, false, x, y+20, 20, renderer->a(0xFFFF));
							
					}), 60);

					if ((Shared -> Buffers) == 2 || (Shared -> ActiveBuffers) == 2) {
						auto *clickableListItem3 = new tsl::elm::MiniListItem(getStringID(Lang::Id_WindowSyncWait), ZeroSyncMode);
						clickableListItem3->setClickListener([](u64 keys) { 
							if ((keys & HidNpadButton_A) && PluginRunning && !configDownload.started) {
								tsl::changeTo<SyncMode>();
								return true;
							}
							return false;
						});
						list->addItem(clickableListItem3);
					}
					auto *clickableListItem3 = new tsl::elm::MiniListItem(getStringID(Lang::Id_SetBuffering));
					clickableListItem3->setClickListener([](u64 keys) { 
						if ((keys & HidNpadButton_A) && PluginRunning && !configDownload.started) {
							tsl::changeTo<SetBuffers>();
							return true;
						}
						return false;
					});
					list->addItem(clickableListItem3);
					break;
				}
				case 2:
					list->addItem(new tsl::elm::CategoryHeader(getStringID(Lang::Id_GPUAPIInterfaceEGL), false));
					break;
				case 3: {
					list->addItem(new tsl::elm::CategoryHeader(getStringID(Lang::Id_GPUAPIInterfaceVulkan), false));

					list->addItem(new tsl::elm::CustomDrawer([this](tsl::gfx::Renderer *renderer, s32 x, s32 y, s32 w, s32 h) {
						
						renderer->drawString(nvnBuffers, false, x, y+20, 20, renderer->a(0xFFFF));
							
					}), 40);

					if ((Shared -> Buffers) >= 2) {
						auto *clickableListItem3 = new tsl::elm::MiniListItem(getStringID(Lang::Id_SetBuffering));
						clickableListItem3->setClickListener([](u64 keys) { 
							if ((keys & HidNpadButton_A) && PluginRunning && !configDownload.started) {
								tsl::changeTo<SetBuffers>();
								return true;
							}
							return false;
						});
						list->addItem(clickableListItem3);
					}
				}
			}
		}

		list->addItem(new tsl::elm::CategoryHeader(getStringID(Lang::Id_FPSLockerPatches), false));

		if (R_FAILED(configValid)) {
			base_height = 154;
		}

		list->addItem(new tsl::elm::CustomDrawer([this](tsl::gfx::Renderer *renderer, s32 x, s32 y, s32 w, s32 h) {
			
			if (R_SUCCEEDED(configValid)) {
				
				renderer->drawString(getStringID(Lang::Id_FoundValidConfigFile), false, x, y+20, 20, renderer->a(0xFFFF));
				renderer->drawString(patchAppliedChar, false, x, y+40, 20, renderer->a(0xFFFF));
				if (R_FAILED(patchValid)) {
					renderer->drawString(patchChar, false, x, y+64, 20, renderer->a(0xF99F));
				}
				else renderer->drawString(patchChar, false, x, y+64, 20, renderer->a(0xFFFF));
				if (progressBar[0] != 0) {
					renderer->drawString(progressBar, false, x+300, y+(base_height), 20, renderer->a(0xF99F));
				}
			}
			else {
				renderer->drawString(lockInvalid, false, x, y+20, 20, renderer->a(0xFFFF));
				if (patchChar[0] != 0) {
					renderer->drawString(patchChar, false, x, y+84, 20, renderer->a(0xF99F));
					if (progressBar[0] != 0) {
						renderer->drawString(progressBar, false, x+300, y+(base_height), 20, renderer->a(0xF99F));
					}
				}
				else renderer->drawString(lockVersionExpected, false, x, y+84, 20, renderer->a(0xFFFF));
			}
				

		}), base_height);

		if (R_SUCCEEDED(configValid)) {
			list->addItem(new tsl::elm::NoteHeader(getStringID(Lang::Id_RememberToRebootTheGameAfterConversion), true, {0xF, 0x3, 0x3, 0xF}));
			auto *clickableListItem = new tsl::elm::MiniListItem(getStringID(Lang::Id_ConvertConfigToPatchFile));
			clickableListItem->setClickListener([](u64 keys) { 
				if ((keys & HidNpadButton_A) && PluginRunning && !configDownload.started) {
					patchValid = LOCK::createPatch(patchPath);
					if (R_SUCCEEDED(patchValid)) {
						snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_PatchFileCreatedSuccessfully));
					}
					else snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_ErrorWhileCreatingPatch), patchValid);
					return true;
				}
				return false;
			});
			list->addItem(clickableListItem);

			auto *clickableListItem2 = new tsl::elm::MiniListItem(getStringID(Lang::Id_DeletePatchFile));
			clickableListItem2->setClickListener([](u64 keys) { 
				if ((keys & HidNpadButton_A) && PluginRunning && !configDownload.started) {
					if (R_SUCCEEDED(patchValid)) {
						remove(patchPath);
						patchValid = 0x202;
						snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_PatchFileDeletedSuccessfully));
					}
					return true;
				}
				return false;
			});
			list->addItem(clickableListItem2);
		}
		if (R_FAILED(configValid)) {
			char temp[128] = "";
			snprintf(temp, sizeof(temp), getStringID(Lang::Id_ThisCanTakeUpTo30Seconds), int(timeout_in_seconds * sources.size()));
			list->addItem(new tsl::elm::NoteHeader(temp, true, {0xF, 0x3, 0x3, 0xF}));
		}
		auto *clickableListItem4 = new tsl::elm::MiniListItem(getStringID(Lang::Id_CheckDownloadConfigFile));
		clickableListItem4->setClickListener([this](u64 keys) { 
			if ((keys & HidNpadButton_A) && PluginRunning && !configDownload.started) {
				error_code = UINT32_MAX;
				snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_CheckingWarehouseForConfig));
				
				// Use the library's existing cache API on the UI path, not the worker.
				tsl::gfx::FontManager::clearCache();
				Result rc = configDownload.start(downloadPatch, 0x20000, 0x3F, -2);
				if (R_FAILED(rc)) error_code = rc;
				return true;
			}
			return false;
		});
		list->addItem(clickableListItem4);

		list->addItem(new tsl::elm::CategoryHeader(getStringID(Lang::Id_Misc), false));

		auto *clickableListItem5 = new tsl::elm::MiniToggleListItem(getStringID(Lang::Id_HaltUnfocusedGame), forceSuspend_save);
		clickableListItem5->setClickListener([this](u64 keys) { 
			if ((keys & HidNpadButton_A) && PluginRunning && !configDownload.started) {
				forceSuspend_save = !forceSuspend_save;
				(Shared -> forceSuspend) = forceSuspend_save;
				saveSettings();
				return true;
			}
			return false;
		});
		list->addItem(clickableListItem5);		

		frame->setContent(list);

        return frame;
    }

	virtual void update() override {
		static uint8_t i = 10;

		if (PluginRunning) {
			if (i > 9) {
				if ((Shared -> patchApplied) == 1) {
					snprintf(patchAppliedChar, sizeof(patchAppliedChar), getStringID(Lang::Id_PatchWasLoadedToGame));
				}
				else if ((Shared -> patchApplied) == 2) {
					snprintf(patchAppliedChar, sizeof(patchAppliedChar), getStringID(Lang::Id_MasterWriteWasLoadedToGame));
				}
				else snprintf(patchAppliedChar, sizeof(patchAppliedChar), getStringID(Lang::Id_PluginDidntApplyPatchToGame));
				switch (Shared -> API) {
					case 1: {
						if (((Shared -> Buffers) >= 2 && (Shared -> Buffers) <= 4)) {
							snprintf(nvnBuffers, sizeof(nvnBuffers), getStringID(Lang::Id_SetActiveAvailableBuffers), (Shared -> SetActiveBuffers), (Shared -> ActiveBuffers), (Shared -> Buffers));
						}
						break;
					}
					case 3: {
						if (((Shared -> Buffers) >= 2 && (Shared -> Buffers) <= 4)) {
							snprintf(nvnBuffers, sizeof(nvnBuffers), getStringID(Lang::Id_ActiveBuffers), (Shared -> Buffers));
						}
						break;
					}
				}
				i = 0;
			}
			else i++;
		}
	}

    virtual bool handleInput(u64 keysDown, u64 keysHeld, const HidTouchState &touchPos, HidAnalogStickState joyStickPosLeft, HidAnalogStickState joyStickPosRight) override {
		if (keysDown & HidNpadButton_B) {
			if (configDownload.started) {
				atomic_store(&cancel_flag, 1);
				configDownload.join();
				atomic_store(&cancel_flag, 0);
				error_code = UINT32_MAX;
			}
			tsl::goBack();
			return true;
		}
		Result rc = error_code;
		if (rc != UINT32_MAX && rc != 0x404) {
			configDownload.join();
			error_code = UINT32_MAX;
			progressBar[0] = 0;
		}
		if (rc == 0x316) {
			snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_ConnectionTimeout));
		}
		else if (rc == 0x212 || rc == 0x312) {
			snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_ConfigIsNotAvailableRC), rc);
		}
		else if (rc == 0x404) {
			const auto total = data_to_download.load();
			if (total > 0) {
				snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_ConfigIsNotAvailableExitNotPossibleUntilFinished));
				snprintf(progressBar, sizeof(progressBar), "%lu%%", (size_t)(data_downloaded.load() * 100) / total);

			}
			else snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_ConfigIsNotAvailableExitNotPossibleUntilFinished));
		}
		else if (rc == 0x405) {
			snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_ConfigIsNotAvailableTimeout));
		}
		else if (rc == 0x406) {
			snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_ConfigIsNotAvailableConnectionError));
		}
		else if (rc == 0x104) {
			snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_NoNewConfigAvailable));
		}
		else if (rc == 0x412) {
			snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_InternetConnectionNotAvailable));
		}
		else if (rc == 0x1001) {
			snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_PatchIsNotNeededForThisGame));
		}
		else if (rc == 0x1002) {
			snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_ThisGameIsNotListedInWarehouse));
		}
		else if (rc == 0x1003) {
			snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_ThisGameIsListedInWarehouseWithDifferentVersionPatchNotNeeded), expected_display_version);
		}
		else if (rc == 0x1004) {
			snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_ThisGameIsListedInWarehouseWithDifferentVersionPatchNeeded), expected_display_version);
		}
		else if (rc == 0x1005) {
			snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_ThisGameIsListedInWarehouseWithDifferentVersionConfigAvailable), expected_display_version);
		}
		else if (rc == 0x1006) {
			snprintf(patchChar, sizeof(patchChar), "%s", getStringID(Lang::Id_ThisGameIsListedInWarehouseConfigNotAvailable));
		}
		else if (R_SUCCEEDED(rc)) {
			FILE* fp = fopen(patchPath, "rb");
			if (fp) {
				fclose(fp);
				remove(patchPath);
			}
			tsl::swapTo<AdvancedGui>();
			return true;
		}
		else if (rc != UINT32_MAX) {
			snprintf(patchChar, sizeof(patchChar), getStringID(Lang::Id_ConnectionErrorRC), rc);
		}
        return false;   // Return true here to signal the inputs have been consumed
    }
};