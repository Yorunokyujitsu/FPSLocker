#pragma once
#include <curl/curl.h>
#include <stdatomic.h>
#include <zlib.h>
#include <stddef.h>

const unsigned char data[] = {
	#embed "titleids_with_patches.bin"
};

std::array<uint64_t, sizeof(data) / 8>* titleids_needing_patch = (std::array<uint64_t, sizeof(data) / 8>*)&data[0];

struct resolutionCalls {
	uint16_t width;
	uint16_t height;
	uint16_t calls;
};

struct NxFpsSharedBlock {
	uint32_t MAGIC;
	uint8_t FPS;
	float FPSavg;
	bool pluginActive;
	uint8_t FPSlocked;
	uint8_t FPSmode;
	uint8_t ZeroSync;
	uint8_t patchApplied;
	uint8_t API;
	uint32_t FPSticks[10];
	uint8_t Buffers;
	uint8_t SetBuffers;
	uint8_t ActiveBuffers;
	uint8_t SetActiveBuffers;
	union {
		struct {
			bool handheld: 1;
			bool docked: 1;
			unsigned int reserved: 6;
		} PACKED ds;
		uint8_t general;
	} displaySync;
	resolutionCalls renderCalls[8];
	resolutionCalls viewportCalls[8];
	bool forceOriginalRefreshRate;
	bool dontForce60InDocked;
	bool forceSuspend;
	uint8_t currentRefreshRate;
	float readSpeedPerSecond;
	uint8_t FPSlockedDocked;
	uint64_t frameNumber;
	int8_t expectedSetBuffers;
} NX_PACKED;

static_assert(sizeof(NxFpsSharedBlock) == 174);

struct DockedAdditionalSettings {
	bool dontForce60InDocked;
	bool fpsTargetWithoutRRMatchLowest;
	bool displaySyncDockedOutOfFocus60;
};

#include "Langs.hpp"

NxFpsSharedBlock* Shared = 0;
uint8_t* refreshRate_shared = 0;
bool _isDocked = false;
bool _def = true;
std::atomic<bool> PluginRunning{false};
bool state = false;
std::atomic<bool> closed{false};
std::atomic<bool> check{false};
bool SaltySD = false;
bool bak = false;
bool plugin = true;
uint8_t SetBuffers_save = 0;
bool forceSuspend_save = false;
char FPSMode_c[64];
char FPSTarget_c[64];
char PFPS_c[32];
char nvnBuffers[96] = "";
char SyncWait_c[32];
bool displaySyncOutOfFocus60 = false;
#ifdef __SWITCH__
	#define systemtickfrequency 19200000
#elif __OUNCE__
	#define systemtickfrequency 31250000
#else
	uint64_t systemtickfrequency = 19200000;
#endif

char configPath[128] = "";
char patchPath[128] = "";
char savePath[64] = "";
uint64_t PID = 0;
uint64_t TID = 0;
uint64_t BID = 0;

Handle remoteSharedMemory = 1;
SharedMemory _sharedmemory = {};
bool SharedMemoryUsed = false;

Result configValid = 10;
Result patchValid = 0x202;
char lockInvalid[96] = "";
char lockVersionExpected[40] = "";
char patchChar[256] = "";
char patchAppliedChar[64] = "";
uint8_t* patchApplied_shared = 0;
struct WorkerThread {
	Thread thread{};
	bool started = false;

	Result start(void (*entry)(void*), size_t stackSize, int priority, int core) {
		Result rc = threadCreate(&thread, entry, nullptr, nullptr, stackSize, priority, core);
		if (R_FAILED(rc)) return rc;
		rc = threadStart(&thread);
		if (R_FAILED(rc)) threadClose(&thread);
		else started = true;
		return rc;
	}

	void join() {
		if (!started) return;
		threadWaitForExit(&thread);
		threadClose(&thread);
		started = false;
	}
};

WorkerThread gameMonitor, titleReader, configDownload;
std::string ZeroSyncMode = "";

bool FileDownloaded = false;
std::atomic<Result> error_code = UINT32_MAX;
bool curl_timeout = false;
uint8_t supportedHandheldRefreshRates[] = {40, 45, 50, 55, 60};
uint8_t supportedHandheldRefreshRatesOLED[] = {45, 50, 55, 60};
Mutex TitlesAccess;


LEvent threadexit = {0};

/// ns ApplicationControlProperty
typedef struct {
    // Keep the on-disk NACP layout independent of the installed libnx version.
    union {
        NacpLanguageEntry lang[16];
        struct {
            u16 buffer_size;
            u8 buffer[0x2FFE];
        } compressed_data;
    } lang_data;
    u8 isbn[0x25];                                                                       ///< Isbn
    u8 startup_user_account;                                                             ///< StartupUserAccount
    u8 user_account_switch_lock;                                                         ///< UserAccountSwitchLock
    u8 add_on_content_registration_type;                                                 ///< AddOnContentRegistrationType
    u32 attribute_flag;                                                                  ///< AttributeFlag
    u32 supported_language_flag;                                                         ///< SupportedLanguageFlag
    u32 parental_control_flag;                                                           ///< ParentalControlFlag
    u8 screenshot;                                                                       ///< Screenshot
    u8 video_capture;                                                                    ///< VideoCapture
    u8 data_loss_confirmation;                                                           ///< DataLossConfirmation
    u8 play_log_policy;                                                                  ///< PlayLogPolicy
    u64 presence_group_id;                                                               ///< PresenceGroupId
    s8 rating_age[0x20];                                                                 ///< RatingAge
    char display_version[0x10];                                                          ///< DisplayVersion
    u64 add_on_content_base_id;                                                          ///< AddOnContentBaseId
    u64 save_data_owner_id;                                                              ///< SaveDataOwnerId
    u64 user_account_save_data_size;                                                     ///< UserAccountSaveDataSize
    u64 user_account_save_data_journal_size;                                             ///< UserAccountSaveDataJournalSize
    u64 device_save_data_size;                                                           ///< DeviceSaveDataSize
    u64 device_save_data_journal_size;                                                   ///< DeviceSaveDataJournalSize
    u64 bcat_delivery_cache_storage_size;                                                ///< BcatDeliveryCacheStorageSize
    u64 application_error_code_category;                                                 ///< ApplicationErrorCodeCategory
    u64 local_communication_id[0x8];                                                     ///< LocalCommunicationId
    u8 logo_type;                                                                        ///< LogoType
    u8 logo_handling;                                                                    ///< LogoHandling
    u8 runtime_add_on_content_install;                                                   ///< RuntimeAddOnContentInstall
    u8 runtime_parameter_delivery;                                                       ///< RuntimeParameterDelivery
    u8 appropriate_age_for_china;                                                        ///< AppropriateAgeForChina
    u8 reserved_x30f5;                                                                   ///< Reserved
    u8 crash_report;                                                                     ///< CrashReport
    u8 hdcp;                                                                             ///< Hdcp
    u64 pseudo_device_id_seed;                                                           ///< SeedForPseudoDeviceId
    char bcat_passphrase[0x41];                                                          ///< BcatPassphrase
    u8 startup_user_account_option;                                                      ///< StartupUserAccountOption
    u8 reserved_for_user_account_save_data_operation[0x6];                               ///< ReservedForUserAccountSaveDataOperation
    u64 user_account_save_data_size_max;                                                 ///< UserAccountSaveDataSizeMax
    u64 user_account_save_data_journal_size_max;                                         ///< UserAccountSaveDataJournalSizeMax
    u64 device_save_data_size_max;                                                       ///< DeviceSaveDataSizeMax
    u64 device_save_data_journal_size_max;                                               ///< DeviceSaveDataJournalSizeMax
    u64 temporary_storage_size;                                                          ///< TemporaryStorageSize
    u64 cache_storage_size;                                                              ///< CacheStorageSize
    u64 cache_storage_journal_size;                                                      ///< CacheStorageJournalSize
    u64 cache_storage_data_and_journal_size_max;                                         ///< CacheStorageDataAndJournalSizeMax
    u16 cache_storage_index_max;                                                         ///< CacheStorageIndexMax
    u8 reserved_x318a;                                                                   ///< Reserved
    u8 runtime_upgrade;                                                                  ///< RuntimeUpgrade
    u32 supporting_limited_applications_licenses;                                        ///< SupportingLimitedApplicationLicenses
    u64 play_log_queryable_application_id[0x10];                                         ///< PlayLogQueryableApplicationId
    u8 play_log_query_capability;                                                        ///< PlayLogQueryCapability
    u8 repair_flag;                                                                      ///< RepairFlag
    u8 program_index;                                                                    ///< ProgramIndex
    u8 required_network_service_license_on_launch;                                       ///< RequiredNetworkServiceLicenseOnLaunchFlag
    u8 application_error_code_prefix;                                                    ///< [20.0.0+] ApplicationErrorCodePrefix
    u8 titles_data_format;                                                               ///< [21.0.0+] TitlesDataFormat
    u8 acd_index;                                                                        ///< [20.0.0+] AcdIndex
    u8 apparent_platform;                                                                ///< [21.0.0+] ApparentPlatform
    NacpNeighborDetectionClientConfiguration neighbor_detection_client_configuration;    ///< NeighborDetectionClientConfiguration
    NacpApplicationJitConfiguration jit_configuration;                                   ///< JitConfiguration
    u16 required_addon_contents_set_binary_descriptor[0x20];                             ///< RequiredAddOnContentsSetBinaryDescriptor
    u8 play_report_permission;                                                           ///< PlayReportPermission
    u8 crash_screenshot_for_prod;                                                        ///< CrashScreenshotForProd
    u8 crash_screenshot_for_dev;                                                         ///< CrashScreenshotForDev
    u8 contents_availability_transition_policy;                                          ///< ContentsAvailabilityTransitionPolicy
    u8 supported_language_flag_for_nx_addon;                                             ///< [21.0.0+] SupportedLanguageFlagForNxAddon
    u64 accessible_launch_required_version[0x8];                                         ///< AccessibleLaunchRequiredVersion
    u8 application_control_data_condition[0x89];                                        ///< [20.0.0+] ApplicationControlDataCondition (unused here)
    u8 initial_program_index;                                                            ///< [20.0.0+] InitialProgramIndex
    u8 reserved_x34d2;                                                                   ///< Reserved
    u32 accessible_program_index_flags;                                                  ///< [20.0.0+] AccessibleProgramIndexFlags
    u8 album_file_export;                                                                ///< [20.0.0+] AlbumFileExport
    u8 reserved_x34d9[0x7];                                                              ///< Reserved
    u8 save_data_certificate_bytes[0x80];                                                ///< [20.0.0+] SaveDataCertificateBytes
    u8 has_in_game_voice_char;                                                           ///< [20.0.0+] HasInGameVoiceChat
    u8 reserved_x3561[0x3];                                                              ///< Reserved
    u32 supported_extra_addon_content_flag;                                              ///< [20.0.0+] SupportedExtraAddOnContentFlag
    u8 has_karaoke_feature;                                                              ///< [21.0.0+] HasKaraokeFeature
    u8 reserved_x3569[0x697];                                                            ///< Reserved
    u8 platform_specific_region[0x400];                                                  ///< [20.0.0+] PlatformSpecificRegion
} NacpStruct2;

static_assert(sizeof(NacpLanguageEntry) == 0x300);
static_assert(offsetof(NacpStruct2, isbn) == 0x3000);
static_assert(offsetof(NacpStruct2, titles_data_format) == 0x3215);
static_assert(offsetof(NacpStruct2, application_control_data_condition) == 0x3448);
static_assert(sizeof(NacpStruct2) == 0x4000);

struct Title
{
	uint64_t TitleID;
	std::string TitleName;
};

struct DisplayData {
	uint32_t pixelClockkHz;
	uint16_t width;
	uint16_t height;
	float refreshRate;
	uint16_t widthFrontPorch;
	uint16_t heightFrontPorch;
	uint16_t widthSync;
	uint16_t heightSync;
	uint16_t widthBackPorch;
	uint16_t heightBackPorch;
};

std::vector<Title> titles;
std::string TV_name = "Unknown";


bool file_exists(const char *filename)
{
    struct stat buffer;
    return stat(filename, &buffer) == 0 ? true : false;
}

void getDockedHighestRefreshRate(uint8_t* highestRefreshRate, uint8_t* setLinkRate = nullptr, uint8_t* setLaneCount = nullptr) {
	if (SaltySD_Connect()) {
		*highestRefreshRate = 60;
		return;
	}
	uint8_t refreshRate = 60;
	uint8_t linkRate = 10;
	uint8_t laneCount = 0;
	Result rc = SaltySD_GetDockedHighestRefreshRate(&refreshRate, &linkRate, &laneCount);
	SaltySD_Term();
	if (R_SUCCEEDED(rc) && setLinkRate) *setLinkRate = linkRate;
	if (R_SUCCEEDED(rc) && setLaneCount) *setLaneCount = laneCount;
	if (R_SUCCEEDED(rc) && refreshRate > 60) *highestRefreshRate = refreshRate;
	else *highestRefreshRate = 60;

}

void LoadDockedModeAllowedSave(DockedModeRefreshRateAllowed &rr, DockedAdditionalSettings &as, int* displayCRC, bool is720p) {
	for (size_t i = 0; i < sizeof(DockedModeRefreshRateAllowed); i++) {
		if (DockedModeRefreshRateAllowedValues[i] == 60 || DockedModeRefreshRateAllowedValues[i] == 50) rr[i] = true;
		else rr[i] = false;
	}
	as.dontForce60InDocked = false;
	as.fpsTargetWithoutRRMatchLowest = false;
	as.displaySyncDockedOutOfFocus60 = false;
	TV_name = "Unknown";
	tsl::hlp::doWithSmSession([]{
		setsysInitialize();
	});
    SetSysEdid edid = {0};
    if (R_FAILED(setsysGetEdid(&edid))) {
		return;
    }
    char path[128] = "";
	int crc32 = crc32Calculate(&edid, sizeof(edid));
	if (displayCRC) *displayCRC = crc32;
    snprintf(path, sizeof(path), "sdmc:/SaltySD/plugins/FPSLocker/ExtDisplays/%08X.ini", crc32);
    if (file_exists(path) == true) {
		FILE* file = fopen(path, "r");
		fseek(file, 0, 2);
		size_t size = ftell(file);
		fseek(file, 0, 0);
		std::string string_data(size, 0);
		fread(string_data.data(), size, 1, file);
		fclose(file);
		if (size == 0) return;
		tsl::hlp::ini::IniData iniData = tsl::hlp::ini::parseIni(string_data);
		if (iniData.contains("Common") == false) {
			return;
		}
		if (iniData["Common"].contains("tvName") == true) {
			TV_name = iniData["Common"]["tvName"];
		}
		if (!is720p) {
			if (iniData["Common"].contains("refreshRateAllowed") == false) {
				return;
			}
			if (iniData["Common"]["refreshRateAllowed"].begin()[0] != '{')
				return;
			if ((iniData["Common"]["refreshRateAllowed"].end()-1)[0] != '}')
				return;
			std::string rrAllowed = std::string(iniData["Common"]["refreshRateAllowed"].begin()+1, iniData["Common"]["refreshRateAllowed"].end()-1);
			for (const auto& word_view : std::views::split(rrAllowed, ',')) {
				std::string temp_string(word_view.begin(), word_view.end());
				int value = 0;
				auto [ptr, ec] = std::from_chars(temp_string.c_str(), &temp_string.c_str()[temp_string.length()], value);
				if (ec != std::errc{}) return;
				for (size_t i = 0; i < sizeof(DockedModeRefreshRateAllowedValues); i++) {
					if (value == DockedModeRefreshRateAllowedValues[i]) {
						rr[i] = true;
						break;
					}
				}
			}
		}
		else {
			if (iniData["Common"].contains("refreshRateAllowed720p") == false) {
				return;
			}
			if (iniData["Common"]["refreshRateAllowed720p"].begin()[0] != '{')
				return;
			if ((iniData["Common"]["refreshRateAllowed720p"].end()-1)[0] != '}')
				return;
			std::string rrAllowed = std::string(iniData["Common"]["refreshRateAllowed720p"].begin()+1, iniData["Common"]["refreshRateAllowed720p"].end()-1);
			for (const auto& word_view : std::views::split(rrAllowed, ',')) {
				std::string temp_string(word_view.begin(), word_view.end());
				int value = 0;
				auto [ptr, ec] = std::from_chars(temp_string.c_str(), &temp_string.c_str()[temp_string.length()], value);
				if (ec != std::errc{}) return;
				for (size_t i = 0; i < sizeof(DockedModeRefreshRateAllowedValues); i++) {
					if (value == DockedModeRefreshRateAllowedValues[i]) {
						rr[i] = true;
						break;
					}
				}
			}
		}
		if (iniData["Common"].contains("allowPatchesToForce60InDocked") == true) {
			as.dontForce60InDocked = (bool)!strncasecmp(iniData["Common"]["allowPatchesToForce60InDocked"].c_str(), "False", 5);
		}
		if (iniData["Common"].contains("matchLowestRefreshRate") == true) {
			as.fpsTargetWithoutRRMatchLowest = (bool)!strncasecmp(iniData["Common"]["matchLowestRefreshRate"].c_str(), "True", 4);
		}
		if (iniData["Common"].contains("bringDefaultRefreshRateWhenOutOfFocus") == true) {
			as.displaySyncDockedOutOfFocus60 = (bool)!strncasecmp(iniData["Common"]["bringDefaultRefreshRateWhenOutOfFocus"].c_str(), "True", 4);
		}
    }
    return;
}

void SaveDockedModeAllowedSave(DockedModeRefreshRateAllowed rr, DockedAdditionalSettings &as, bool is720p) {
	tsl::hlp::doWithSmSession([]{
		setsysInitialize();
	});
    SetSysEdid edid = {0};
    if (R_FAILED(setsysGetEdid(&edid))) {
		return;
    }
    char path[128] = "";
	DockedModeRefreshRateAllowed rr_impl = {0};
	DockedAdditionalSettings as_impl = {0};
	LoadDockedModeAllowedSave(rr_impl, as_impl, nullptr, !is720p);
    snprintf(path, sizeof(path), "sdmc:/SaltySD/plugins/FPSLocker/ExtDisplays/%08X.ini", crc32Calculate(&edid, sizeof(edid)));
    FILE* file = fopen(path, "w");
    if (file) {
		std::string allowedRR = "{";
		std::string allowedRR720p = "{";
		if (!is720p) {
			for (size_t i = 0; i < sizeof(DockedModeRefreshRateAllowed); i++) {
				if (rr[i]) {
					allowedRR += std::to_string(DockedModeRefreshRateAllowedValues[i]);
					allowedRR += ",";
				}
				if (rr_impl[i]) {
					allowedRR720p += std::to_string(DockedModeRefreshRateAllowedValues[i]);
					allowedRR720p += ",";
				}
			}		
		}
		else {
			for (size_t i = 0; i < sizeof(DockedModeRefreshRateAllowed); i++) {
				if (rr[i]) {
					allowedRR720p += std::to_string(DockedModeRefreshRateAllowedValues[i]);
					allowedRR720p += ",";
				}
				if (rr_impl[i]) {
					allowedRR += std::to_string(DockedModeRefreshRateAllowedValues[i]);
					allowedRR += ",";
				}
			}
		}
		allowedRR.erase(allowedRR.end()-1);
		allowedRR += "}";
		allowedRR720p.erase(allowedRR720p.end()-1);
		allowedRR720p += "}";
		fwrite("[Common]\n", strlen("[Common]\n"), 1, file);
		fwrite("tvName=", strlen("tvName="), 1, file);
		fwrite(TV_name.c_str(), TV_name.length(), 1, file);
		fwrite("\n", 1, 1, file);
		fwrite("refreshRateAllowed=", strlen("refreshRateAllowed="), 1, file);
		fwrite(allowedRR.c_str(), allowedRR.length(), 1, file);
		fwrite("\n", 1, 1, file);
		std::string df60 = (as.dontForce60InDocked ? "False" : "True");
		std::string fpst = (as.fpsTargetWithoutRRMatchLowest ? "True" : "False");
		std::string dsdo = (as.displaySyncDockedOutOfFocus60 ? "True" : "False");
		fwrite("allowPatchesToForce60InDocked=", strlen("allowPatchesToForce60InDocked="), 1, file);
		fwrite(df60.c_str(), df60.length(), 1, file);
		fwrite("\n", 1, 1, file);
		fwrite("matchLowestRefreshRate=", strlen("matchLowestRefreshRate="), 1, file);
		fwrite(fpst.c_str(), fpst.length(), 1, file);
		fwrite("\n", 1, 1, file);
		fwrite("bringDefaultRefreshRateWhenOutOfFocus=", strlen("bringDefaultRefreshRateWhenOutOfFocus="), 1, file);
		fwrite(dsdo.c_str(), dsdo.length(), 1, file);
		fwrite("\n", 1, 1, file);
		fwrite("refreshRateAllowed720p=", 23, 1, file);
		fwrite(allowedRR720p.c_str(), allowedRR720p.length(), 1, file);
		fwrite("\n", 1, 1, file);
        fclose(file);

    }
    return;
}

char expected_display_version[0x10] = "";

_Atomic(int) cancel_flag = 0;

std::atomic<curl_off_t> data_to_download = 0;
std::atomic<curl_off_t> data_downloaded = 0;

static int xfer_callback(void *clientp, curl_off_t dltotal, curl_off_t dlnow,
                         curl_off_t ultotal, curl_off_t ulnow) {
	data_to_download = dltotal;
	data_downloaded = dlnow;
    if (atomic_load(&cancel_flag)) {
        return 1; // Abort
    }
    return 0;
}

std::array sources = {
	std::pair<const char*, const char*>("https://gitee.com/sskyswitch/FPSLocker-Warehouse/raw/v4/", ""),
	std::pair<const char*, const char*>("https://raw.githubusercontent.com/masagrator/FPSLocker-Warehouse/v4/", "")
};

/**
 * @brief Gets the \ref NsApplicationControlData for the specified application.
 * @note Only available on [21.0.0+]. Faster than nsGetApplicationControlData2 while having the same functionality.
 * @param[in] source Source, official sw uses ::NsApplicationControlSource_Storage.
 * @param[in] application_id ApplicationId.
 * @param[out] buffer \ref NsApplicationControlData
 * @param[in] flag1 Default is 0. 0xFF speeds up execution.
 * @param[in] flag2 Default is 0.
 * @param[in] size Size of the buffer.
 * @param[out] actual_size Actual output size.
 * @param[out] unk Returned with size, always 0.
 */
Result nsGetApplicationControlData3(NsApplicationControlSource source, u64 application_id, NsApplicationControlData* buffer, size_t size, u8 flag1, u8 flag2, u64* actual_size) {
    Service srv={0}, *srv_ptr = &srv;
    Result rc=0;
    u32 cmd_id = 20;
    rc = nsGetReadOnlyApplicationControlDataInterface(&srv);

    const struct {
        u8 source;
        u8 flags[2];
        u8 pad[5];
        u64 application_id;
    } in = { source, {flag1, flag2}, {0}, application_id };

    struct {
		u32 unk1;
		u32 size;
		u32 unk2;
	} tmp;

    if (R_SUCCEEDED(rc)) rc = serviceDispatchInOut(srv_ptr, cmd_id, in, tmp,
        .buffer_attrs = { SfBufferAttr_HipcMapAlias | SfBufferAttr_Out },
        .buffers = { { buffer, size } },
    );
    if (R_SUCCEEDED(rc)) {
        if (actual_size) *actual_size = tmp.size;
    }

    serviceClose(&srv);
    return rc;
}

/**
 * @brief GetApplicationTitle. Returns \ref NacpLanguageEntry matching currently set system language for each specified ApplicationId.
 * @note The data available with \ref asyncValueGet is a s32 for the offset within the buffer where the output data is located, \ref asyncValueGetSize returns the total byte-size of the data located here. The data located here is the \ref NacpLanguageEntry for each specified ApplicationId.
 * @note Only available on [20.0.0+].
 * @note NacpLanguageEntry is decompressed when necessary only on [21.0.0+].
 * @param[out] a \ref AsyncValue
 * @param[in] source Source, official sw uses ::NsApplicationControlSource_Storage.
 * @param[in] application_ids Input array of ApplicationIds.
 * @param[in] count Size of the application_ids array in entries.
 * @param buffer 0x1000-byte aligned buffer for TransferMemory. This buffer must not be accessed until the async operation finishes.
 * @param[in] size 0x1000-byte aligned buffer size for TransferMemory. This must be at least: count*sizeof(\ref NacpLanguageEntry) + count*sizeof(u64) + sizeof(\ref NsApplicationControlData).
 */
Result nsGetApplicationTitle(AsyncValue *a, NsApplicationControlSource source, const u64 *application_ids, s32 count, void* buffer, size_t size) {
    if (hosversionBefore(20,0,0))
        return MAKERESULT(Module_Libnx, LibnxError_IncompatSysVer);

    Result rc=0;
    TransferMemory tmem={0};
	Service srv={0};
	u32 cmd_id = 10;

    rc = tmemCreateFromMemory(&tmem, buffer, size, Perm_R);
    if (R_FAILED(rc))
		return rc;

	rc = nsGetReadOnlyApplicationControlDataInterface(&srv);

	if (R_SUCCEEDED(rc)) {
		const struct {
			u8 source;
			u8 pad[7];
			u64 size;
		} in = { source, {0}, tmem.size };

		memset(a, 0, sizeof(*a));
		Handle event = INVALID_HANDLE;
		rc = serviceDispatchIn(&srv, cmd_id, in,
			.buffer_attrs = { SfBufferAttr_HipcMapAlias | SfBufferAttr_In },
			.buffers = { { application_ids, count*sizeof(u64) } },
			.in_num_handles = 1,
			.in_handles = { tmem.handle },
			.out_num_objects = 1,
			.out_objects = &a->s,
			.out_handle_attrs = { SfOutHandleAttr_HipcCopy },
			.out_handles = &event,
		);

		if (R_SUCCEEDED(rc))
			eventLoadRemote(&a->event, event, false);

		serviceClose(&srv);
	}

	tmemClose(&tmem);

    return rc;
}

void sendConfirmation(Result temp_error_code) {
	static uint64_t last_TID_checked = 0;
	if (TID == last_TID_checked) return;
	s32 appContentMetaStatusSize = 0;
	// This optional report must not abort a completed lookup on a small heap.
	auto* appControlData = static_cast<NsApplicationControlData*>(calloc(1, sizeof(NsApplicationControlData)));
	if (!appControlData) return;
	NsApplicationContentMetaStatus appContentMetaStatus[2]{};
	char display_version[sizeof(appControlData -> nacp.display_version)] = "";
	uint32_t version = 0;
	Result rc = 1;
	if (hosversionBefore(19,0,0)) {
		rc = nsGetApplicationControlData(NsApplicationControlSource_Storage, TID, appControlData, sizeof(NsApplicationControlData), nullptr);
	}
	else if (hosversionBefore(21,0,0)) {
		rc = nsGetApplicationControlData2(NsApplicationControlSource_Storage, TID, appControlData, sizeof(NsApplicationControlData), 0xFF, 0, nullptr, nullptr);
	}
	else rc = nsGetApplicationControlData3(NsApplicationControlSource_Storage, TID, appControlData, sizeof(NsApplicationControlData), 0xFF, 0, nullptr);

	if (R_SUCCEEDED(rc)) {
		memcpy(display_version, appControlData->nacp.display_version, sizeof(display_version) - 1);
		if (R_SUCCEEDED(nsListApplicationContentMetaStatus(TID, 0, appContentMetaStatus, 2, &appContentMetaStatusSize)) && appContentMetaStatusSize > 0) {
			u32 index = 0;
			if (appContentMetaStatusSize == 2 && appContentMetaStatus[1].meta_type == NcmContentMetaType_Patch) index = 1;
			version = appContentMetaStatus[index].version / 65536;
		}
	}
	free(appControlData);

	if (TID != last_TID_checked) {
		last_TID_checked = TID;
		CURL *curl_ga = curl_easy_init();
		if (curl_ga) {
			const char macro_id[] = "\x41\x4B\x66\x79\x63\x62\x78\x72\x77\x45\x30\x51\x66\x75\x39\x34\x4A\x38\x44\x6E\x69\x53\x46\x6A\x33\x61\x73\x73\x6C\x68\x78\x42\x46\x43\x2D\x50\x52\x7A\x50\x64\x55\x6E\x37\x41\x5F\x4C\x4D\x61\x69\x37\x4F\x56\x57\x42\x70\x6E\x62\x73\x61\x53\x77\x55\x4D\x42\x72\x44\x69\x45\x69\x6F\x57\x65\x33\x77";
			const char m_template[] = "\x68\x74\x74\x70\x73\x3a\x2f\x2f\x73\x63\x72\x69\x70\x74\x2e\x67\x6f\x6f\x67\x6c\x65\x2e\x63\x6f\x6d\x2f\x6d\x61\x63\x72\x6f\x73\x2f\x73\x2f\x25\x73\x2f\x65\x78\x65\x63\x3f\x54\x49\x44\x3d\x25\x30\x31\x36\x6c\x58\x26\x42\x49\x44\x3d\x25\x30\x31\x36\x6c\x58\x26\x56\x65\x72\x73\x69\x6f\x6e\x3d\x25\x64\x26\x44\x69\x73\x70\x6c\x61\x79\x56\x65\x72\x73\x69\x6f\x6e\x3d\x25\x73\x26\x46\x6f\x75\x6e\x64\x3d\x25\x64\x26\x4e\x52\x4f\x3d\x25\x30\x31\x36\x6c\x58\x26\x41\x70\x70\x56\x65\x72\x73\x69\x6f\x6e\x3d\x25\x73";
			char link[256] = "";
			MemoryInfo mem = {0};
			u32 pageinfo = 0;
			svcQueryMemory(&mem, &pageinfo, (uintptr_t)&file_exists);

			char* display_version_converted = curl_easy_escape(curl_ga, display_version, 0);
			if (!display_version_converted) { curl_easy_cleanup(curl_ga); return; }
			uint8_t valid = 1;
			if (temp_error_code == 0x404) valid = 0;
			else if (temp_error_code == 0x312) valid = 2;
			else valid = 3;
			snprintf(link, sizeof(link), m_template, macro_id, TID, BID, version, display_version_converted, valid, *(uint64_t*)(mem.addr + 64), APP_VERSION);
			curl_free(display_version_converted);

			curl_easy_setopt(curl_ga, CURLOPT_URL, link);
			curl_easy_setopt(curl_ga, CURLOPT_SSL_VERIFYPEER, 0L);
			curl_easy_setopt(curl_ga, CURLOPT_SSL_VERIFYHOST, 0L);
			curl_easy_setopt(curl_ga, CURLOPT_TIMEOUT_MS, 1000);
			curl_easy_setopt(curl_ga, CURLOPT_BUFFERSIZE, 8192L);
			curl_easy_perform(curl_ga);
			curl_easy_cleanup(curl_ga);
		}
	}
}

#define timeout_in_seconds 30

// Inspect only the matching table row. A partial or changed README is a lookup failure.
Result warehouseRowStatus(std::string_view row, uint64_t build) {
    char tag[24];
    const auto end = row.find(") |");
	if (end == row.npos) return 0x1007;
	const auto entries = row.substr(0, end);
	const auto comma = entries.rfind(", ");
	if (comma != entries.npos) {
		const auto version = entries.substr(comma + 2);
		if (!version.empty() && version.front() != 'v' && version.size() < sizeof(expected_display_version)) {
			memcpy(expected_display_version, version.data(), version.size());
			expected_display_version[version.size()] = 0;
		}
	}
	snprintf(tag, sizeof(tag), "`%016lX` (", build);
	const auto match = entries.find(tag);
	if (match != entries.npos) {
		const auto state = entries.substr(match + strlen(tag));
		if (state.starts_with("◯")) return 0x1001;
		if (state.starts_with("❌")) return 0x1006;
		return 0x1007;
	}
	const auto last = entries.rfind(" (");
	if (last == entries.npos) return 0x1007;
	const auto state = entries.substr(last + 2);
	if (state.starts_with("◯")) return 0x1003;
	if (state.starts_with("❌")) return 0x1004;
	if (state.starts_with("[")) return 0x1005;
	return 0x1007;
}

// Scan the downloaded file with fixed scratch space. Materialize only the
// matching row, even when its title ID straddles two read buffers.
Result warehouseStatus(FILE* file, uint64_t title, uint64_t build) {
    expected_display_version[0] = 0;
    constexpr std::string_view header = "# FPSLocker Warehouse";
    char chunk[1024];
    if (fseek(file, 0, SEEK_SET) || fread(chunk, 1, header.size(), file) != header.size() ||
        memcmp(chunk, header.data(), header.size())) return 0x1007;

    char tag[20];
    snprintf(tag, sizeof(tag), "`%016lX`", title);
    const size_t tagSize = strlen(tag);
    size_t matched = 0;
    long start = -1;
    long pos = static_cast<long>(header.size());
    size_t count;
    while ((count = fread(chunk, 1, sizeof(chunk), file)) != 0) {
        size_t i = 0;
        for (; i < count; ++i, ++pos) {
            if (start < 0) {
                if (chunk[i] == tag[matched]) ++matched;
                else matched = chunk[i] == tag[0] ? 1 : 0;
                if (matched == tagSize) start = pos + 1 - static_cast<long>(tagSize);
            } else if (chunk[i] == '\n') {
                break;
            }
        }
        if (i < count) break;
    }
    if (ferror(file)) return 0x1007;
    if (start < 0) return 0x1002;
    const size_t length = static_cast<size_t>(pos - start);
    // A malformed response with a missing newline must not exhaust the overlay heap.
    if (length > 32 * 1024 || fseek(file, start, SEEK_SET)) return 0x1007;
    std::unique_ptr<char, decltype(&free)> row(static_cast<char*>(malloc(length)), &free);
    if (!row || fread(row.get(), 1, length, file) != length) return 0x1007;
    return warehouseRowStatus({row.get(), length}, build);
}

static CURL* createDownloadCurl() {
    CURL* curl = curl_easy_init();
    if (!curl) return nullptr;
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0");
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, xfer_callback);
    curl_easy_setopt(curl, CURLOPT_BUFFERSIZE, 8192L);
    return curl;
}

Result downloadPatchImpl(const char* source, const char* suffix) {


	Result temp_error_code = -1;

	curl_timeout = false;

	uint64_t startTick = svcGetSystemTick();
	uint64_t timeoutTick = startTick + (timeout_in_seconds * systemtickfrequency);
	long msPeriod = (timeoutTick - svcGetSystemTick()) / (systemtickfrequency / 1000);

	CURL *curl = createDownloadCurl();
    if (!curl) return 0x21B;

    if (curl) {

		char download_path[256] = "";
		char file_path[192] = "";
		snprintf(download_path, sizeof(download_path), "sdmc:/SaltySD/plugins/FPSLocker/patches/%016lX/", TID);
		
		std::filesystem::create_directories(download_path);

		snprintf(file_path, sizeof(file_path), "sdmc:/SaltySD/plugins/FPSLocker/patches/%016lX/temp.yaml", TID);

		FILE* fp = fopen(file_path, "wb+");
		if (!fp) {
			curl_easy_cleanup(curl);
			return 0x101;
		}

		//FILE* logfileerr = fopen("sdmc:/log_err.txt", "ab");

		snprintf(download_path, sizeof(download_path), "%sSaltySD/plugins/FPSLocker/patches/%016lX/%016lX.yaml%s", source, TID, BID, suffix);
        curl_easy_setopt(curl, CURLOPT_URL, download_path);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        curl_easy_setopt(curl, CURLOPT_FORBID_REUSE, 1L);
		msPeriod = (timeoutTick - svcGetSystemTick()) / (systemtickfrequency / 1000);
		curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, msPeriod);

        CURLcode res = curl_easy_perform(curl);
		
		fclose(fp);
		//fclose(logfileerr);
		if (res != CURLE_OK) {
			remove(file_path);
			if (res == CURLE_OPERATION_TIMEDOUT) temp_error_code = 0x316;
			else temp_error_code = 0x200 + res;
		}
		else {
			long http_code = 0;
			curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
			if (http_code == 200) {
				temp_error_code = 0;
			}
			else if (http_code == 404 || http_code == 400) {
				temp_error_code = 0x404;
			}
			else temp_error_code = 0x312;
			if (temp_error_code) remove(file_path);
		}

		if (!temp_error_code) {
            fp = fopen(file_path, "rb");
            if (!fp) { curl_easy_cleanup(curl); return 0x101; }
            char chunk[1024], previous[1024];
            FILE* existing = fopen(configPath, "rb");
            bool same = existing != nullptr;
            size_t length = 0, n;
            while ((n = fread(chunk, 1, sizeof(chunk), fp)) != 0) {
                length += n;
                if (length > sizeof(LOCK::configBuffer) - 2) break;
                if (same && (fread(previous, 1, n, existing) != n || memcmp(chunk, previous, n))) same = false;
            }
            const bool validSize = !ferror(fp) && length > 0 && length <= sizeof(LOCK::configBuffer) - 2 && feof(fp);
            if (same) same = fgetc(existing) == EOF && !ferror(existing);
            if (existing) fclose(existing);
            fclose(fp);
            if (!validSize) { remove(file_path); curl_easy_cleanup(curl); return 0x101; }
            if (same) { remove(file_path); curl_easy_cleanup(curl); return 0x104; }

            // Stage only the actual file size, preserving the current parsed config
            // if an SD read or rename fails. Release it before YAML parsing.
            std::unique_ptr<char, decltype(&free)> contents(static_cast<char*>(malloc(length)), &free);
            if (!contents) { remove(file_path); curl_easy_cleanup(curl); return 0x21B; }
            fp = fopen(file_path, "rb");
            if (!fp) { remove(file_path); curl_easy_cleanup(curl); return 0x101; }
            const bool readOk = fread(contents.get(), 1, length, fp) == length && !ferror(fp) && fgetc(fp) == EOF && !ferror(fp);
            fclose(fp);
            if (!readOk) { remove(file_path); curl_easy_cleanup(curl); return 0x101; }

			{
				// FAT backends may reject renaming over an existing file.
				if (rename(file_path, configPath) != 0) {
					const std::string backup = std::string(configPath) + ".bak";
					if (!file_exists(configPath) || file_exists(backup.c_str()) || rename(configPath, backup.c_str()) != 0) {
						if (curl) curl_easy_cleanup(curl);
						return 0x101;
					}
					if (rename(file_path, configPath) != 0) {
						rename(backup.c_str(), configPath);
						if (curl) curl_easy_cleanup(curl);
						return 0x101;
					}
					remove(backup.c_str());
				}
				FileDownloaded = true;
				memcpy(LOCK::configBuffer, contents.get(), length);
                contents.reset();
                LOCK::parseConfigBuffer(length);
				size_t root_id = LOCK::tree.root_id();
				if (LOCK::tree.is_map(root_id) && LOCK::tree.find_child(root_id, "Addons") != c4::yml::NONE && !LOCK::tree["Addons"].is_keyval() && LOCK::tree["Addons"].num_children() > 0) {
					curl_easy_setopt(curl, CURLOPT_FORBID_REUSE, 0L);
                    for (size_t i = 0; i < LOCK::tree["Addons"].num_children(); i++) {
						std::string temp = "";
						LOCK::tree["Addons"][i] >> temp;
						std::string dpath = source + temp;
						std::string path = "sdmc:/" + temp;
						strncpy(&download_path[0], dpath.c_str(), 255);
						strncpy(&file_path[0], path.c_str(), 191);
						curl_easy_setopt(curl, CURLOPT_URL, download_path);
						msPeriod = (timeoutTick - svcGetSystemTick()) / (systemtickfrequency / 1000);
						if (msPeriod < 1000) msPeriod = 1000;
						curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, msPeriod);
						FILE* fp = fopen(file_path, "wb");
						if (!fp) {
							std::filesystem::create_directories(std::filesystem::path(file_path).parent_path());
							fp = fopen(file_path, "wb");
						}
						if (fp) {
							curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
							res = curl_easy_perform(curl);
							fclose(fp);
						}
					}
				}
			}
		}
		else if (temp_error_code == 0x404) {
			error_code = 0x404;
            curl_easy_setopt(curl, CURLOPT_FORBID_REUSE, 0L);
			std::string readme_path = source;
			readme_path += "README.md";
			readme_path += suffix;
			curl_easy_setopt(curl, CURLOPT_URL, readme_path.c_str());
			data_to_download = 0;
			data_downloaded = 0;
			fp = fopen("sdmc:/SaltySD/plugins/FPSLocker/patches/README.md", "wb+");
			if (!fp) {
				curl_easy_cleanup(curl);
				return 0x101;
			}
			curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
			msPeriod = (timeoutTick - svcGetSystemTick()) / (systemtickfrequency / 1000);
			if (msPeriod < 1000) msPeriod = 1000;
			curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, msPeriod);
			CURLcode res = curl_easy_perform(curl);
			if (res == CURLE_OK) {
				long http_code = 0;
				curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
				if (http_code != 200) {
					fclose(fp);
					remove("sdmc:/SaltySD/plugins/FPSLocker/patches/README.md");
					curl_easy_cleanup(curl);
					return 0x406;
				}
				curl_easy_cleanup(curl);
                curl = nullptr;
                temp_error_code = warehouseStatus(fp, TID, BID);
			}
			else if (res == CURLE_OPERATION_TIMEDOUT) {
				temp_error_code = 0x405;
			}
			else if (res == CURLE_OUT_OF_MEMORY) temp_error_code = 0x21B;
            else temp_error_code = 0x406;
			fclose(fp);
			remove("sdmc:/SaltySD/plugins/FPSLocker/patches/README.md");
		}

        if (curl) curl_easy_cleanup(curl);
    }

	return temp_error_code;
}

void updateErrorcode(Result rc, Result* last_error_code, Result* last_bad_error_code) {
	if (rc > 0 && rc < 0x1000) {
		*last_bad_error_code = rc;
	}
	else *last_error_code = rc;
}

void downloadPatch(void*) {

	if (!TID || !BID) {
		error_code = 0x316;
		return;
	}

	static const SocketInitConfig socketInitConfig = {

        .tcp_tx_buf_size = 0x800,
        .tcp_rx_buf_size = 0x8000,
        .tcp_tx_buf_max_size = 0x4000,
        .tcp_rx_buf_max_size = 0x20000,

        .udp_tx_buf_size = 512,
        .udp_rx_buf_size = 512,

        .sb_efficiency = 1,
		.bsd_service_type = BsdServiceType_Auto
    };

	Result init = smInitialize();
	if (R_FAILED(init)) { error_code = init; return; }
	init = nifmInitialize(NifmServiceType_User);
	if (R_FAILED(init)) { smExit(); error_code = init; return; }
	u32 dummy = 0;
	NifmInternetConnectionType NifmConnectionType = (NifmInternetConnectionType)-1;
	NifmInternetConnectionStatus NifmConnectionStatus = (NifmInternetConnectionStatus)-1;
	if (R_FAILED(nifmGetInternetConnectionStatus(&NifmConnectionType, &dummy, &NifmConnectionStatus)) || NifmConnectionStatus != NifmInternetConnectionStatus_Connected) {
		nifmExit();
		smExit();
		error_code = 0x412;
		return;
	}
	nifmExit();
	init = socketInitialize(&socketInitConfig);
	if (R_FAILED(init)) { smExit(); error_code = init; return; }
	CURLcode curlInit = curl_global_init(CURL_GLOBAL_DEFAULT);
	if (curlInit != CURLE_OK) {
		socketExit();
		smExit();
		error_code = 0x200 + curlInit;
		return;
	}

	Result last_error_code = UINT32_MAX;
	Result last_bad_error_code = 0x316;
	bool exitImmediately = false;
	for (size_t i = 0; i < sources.size(); i++) {
        Result rc = downloadPatchImpl(sources[i].first, sources[i].second);
		if (atomic_load(&cancel_flag)) {
			last_error_code = 0x312;
			exitImmediately = true;
			break;
		}
		updateErrorcode(rc, &last_error_code, &last_bad_error_code);
		if (R_SUCCEEDED(rc)) break;
	}
	if (last_error_code == UINT32_MAX) last_error_code = last_bad_error_code;
	if (!exitImmediately && last_error_code != 0x21B && !atomic_load(&cancel_flag)) sendConfirmation(last_error_code);
    curl_global_cleanup();
	socketExit();
	smExit();
	error_code = last_error_code;
	return;
}

void loopThread(void*) {
	const u64 originalPid = PID;
	do {
		u64 currentPid = 0;
		if (R_FAILED(pmdmntGetApplicationProcessId(&currentPid)) || currentPid != originalPid) break;
	} while(!leventWait(&threadexit, 1'000'000'000));
	PluginRunning = false;
	check = false;
	closed = true;
}

uint64_t getBID() {
	u64 BID_temp = 0;

	if (R_SUCCEEDED(ldrDmntInitialize())) {
		LoaderModuleInfo* module_infos = (LoaderModuleInfo*)malloc(sizeof(LoaderModuleInfo) * 16);
		s32 module_infos_count = 0;
		Result ret = ldrDmntGetProcessModuleInfo(PID, module_infos, 16, &module_infos_count);
		ldrDmntExit();

		if (R_SUCCEEDED(ret)) {
			for (int itr = 0; itr < module_infos_count; itr++) {
				static u64 comp_address = 0;
				if (!comp_address) {
					comp_address = module_infos[itr].base_address;
					continue;
				}
				if ((module_infos[itr].base_address - comp_address == 0x4000) || (module_infos[itr].base_address - comp_address == 0x6000) || (module_infos[itr].base_address - comp_address == 0x5000)) {
					for (int itr2 = 0; itr2 < 8; itr2++) {
						*(uint8_t*)((uint64_t)&BID_temp+itr2) = module_infos[itr].build_id[itr2];
					}
					BID_temp = __builtin_bswap64(BID_temp);
					itr = module_infos_count;
				}
				else comp_address = module_infos[itr].base_address;
			}
		}
		free(module_infos);
	}

	return BID_temp;
}

bool LoadSharedMemory() {
	if (SaltySD_Connect())
		return false;

	Result rc = SaltySD_GetSharedMemoryHandle(&remoteSharedMemory);
	SaltySD_Term();
	if (R_FAILED(rc)) return false;

	shmemLoadRemote(&_sharedmemory, remoteSharedMemory, 0x1000, Perm_Rw);
	if (!shmemMap(&_sharedmemory)) {
		SharedMemoryUsed = true;
		return true;
	}
	shmemClose(&_sharedmemory);
	return false;
}

ptrdiff_t searchSharedMemoryBlock(uintptr_t base) {
	ptrdiff_t search_offset = 0;
	while (search_offset + sizeof(NxFpsSharedBlock) <= 0x1000) {
		uint32_t* MAGIC_shared = (uint32_t*)(base + search_offset);
		if (*MAGIC_shared == 0x465053) {
			return search_offset;
		}
		else search_offset += 4;
	}
	return -1;
}

bool CheckPort () {
	Handle saltysd;
	for (int i = 0; i < 67; i++) {
		if (R_SUCCEEDED(svcConnectToNamedPort(&saltysd, "InjectServ"))) {
			svcCloseHandle(saltysd);
			break;
		}
		else {
			if (i == 66) return false;
			svcSleepThread(1'000'000);
		}
	}
	for (int i = 0; i < 67; i++) {
		if (R_SUCCEEDED(svcConnectToNamedPort(&saltysd, "InjectServ"))) {
			svcCloseHandle(saltysd);
			return true;
		}
		else svcSleepThread(1'000'000);
	}
	return false;
}

// Returns true if decompressed correctly.
bool nacp_decompress(NsApplicationControlData* appControlData)
{	
	
	NacpStruct2* nacp = (NacpStruct2*)&(appControlData -> nacp);
	Bytef* temp_buffer = (Bytef*)calloc(32, sizeof(NacpLanguageEntry));
	if (!temp_buffer)
		return false;

    z_stream strm = {0};

    if (inflateInit2(&strm, -15) != Z_OK) {
		free(temp_buffer);
        return false;
	}

    strm.next_in   = (Bytef*)nacp->lang_data.compressed_data.buffer;
    strm.avail_in  = nacp->lang_data.compressed_data.buffer_size;
    strm.next_out  = temp_buffer;
    strm.avail_out = sizeof(NacpLanguageEntry[32]);

    int ret = inflate(&strm, Z_FINISH);
	bool res = false;
    if (ret == Z_STREAM_END) {
		memcpy(&appControlData->nacp, temp_buffer, 0x3000);
		res = true;
	}

    inflateEnd(&strm);
	free(temp_buffer);
    return res;
}

std::string getAppName(uint64_t Tid)
{
	NsApplicationControlData* appControlData = (NsApplicationControlData*)malloc(sizeof(NsApplicationControlData));

	Result rc = -1;
	if (hosversionBefore(19,0,0)) {
		rc = nsGetApplicationControlData(NsApplicationControlSource::NsApplicationControlSource_Storage, Tid, appControlData, sizeof(NsApplicationControlData), nullptr);
	}
	//This is faster by 30% than function above on 19.0.0-20.5.0
	else if (hosversionBefore(21,0,0)) {
		rc = nsGetApplicationControlData2(NsApplicationControlSource::NsApplicationControlSource_Storage, Tid, appControlData, sizeof(NsApplicationControlData), 0xFF, 0, nullptr, nullptr);
	}
	//This is faster by 10% than function above on 21.0.0-21.2.0
	else if (hosversionBefore(22,0,0)) {
		rc = nsGetApplicationControlData3(NsApplicationControlSource::NsApplicationControlSource_Storage, Tid, appControlData, sizeof(NsApplicationControlData), 0xFF, 0, nullptr);
	}
	if (R_FAILED(rc)) {
		free(appControlData);
		char returnTID[18];
		sprintf(returnTID, "%016lx-", Tid);
		return (std::string)returnTID;
	}

	NacpStruct2* nacp = (NacpStruct2*)&(appControlData -> nacp);
	if (nacp->titles_data_format == 1) {
		if (!nacp_decompress(appControlData)) {
			free(appControlData);
			char returnTID[18];
			sprintf(returnTID, "%016lx-", Tid);
			return (std::string)returnTID;			
		}
	}
	
	NacpLanguageEntry* languageEntry = &nacp->lang_data.lang[getNacpLanguage()];
	if (languageEntry->name[0] == 0) {
		for (size_t i = 0; i < 16; i++) {
			if (nacp->lang_data.lang[i].name[0] != 0) {
				languageEntry = &nacp->lang_data.lang[i];
				break;
			}
		}
	}
	if (languageEntry->name[0] == 0) {
		free(appControlData);
		char returnTID[18];
		sprintf(returnTID, "0x%X", rc);
		return (std::string)returnTID;
	}
	std::string to_return = languageEntry->name;
	free(appControlData);
	return to_return;
}

Result getTitles(int32_t count)
{
	NsApplicationRecord* appRecords = (NsApplicationRecord*)malloc(count * sizeof(NsApplicationRecord));
	int32_t actualAppRecordCnt = 0;
	Result rc = nsListApplicationRecord(appRecords, count, 0, &actualAppRecordCnt);
	if (R_FAILED(rc)) {
		free(appRecords);
		return rc;
	}
	uint64_t* TIDs = (uint64_t*)malloc(actualAppRecordCnt*sizeof(uint64_t));
	for (int32_t i = 0; i < actualAppRecordCnt; i++) {
		TIDs[i] = appRecords[i].application_id;
	}
	free(appRecords);
	if (hosversionBefore(22,0,0)) for (int32_t i = 0; i < actualAppRecordCnt; i++) {
		uint64_t m_TID = TIDs[i];
		if (m_TID != 0) {
			Title title;
			title.TitleID = m_TID;
			title.TitleName = getAppName(m_TID);
			mutexLock(&TitlesAccess);
			titles.emplace_back(title);
			mutexUnlock(&TitlesAccess);
		}
	}
	else {
		size_t size = ((actualAppRecordCnt * 0x308) + sizeof(NsApplicationControlData) + 0x1000) & ~0xFFF;
		void* buffer = aligned_alloc(0x1000, size);
		AsyncValue _asyncValue;
		rc = nsGetApplicationTitle(&_asyncValue, NsApplicationControlSource_Storage, TIDs, actualAppRecordCnt, buffer, size);
		if (R_FAILED(rc)) {
			free(TIDs);
			free(buffer);
			return rc;
		}
		s32 offset;
		rc = asyncValueGet(&_asyncValue, &offset, sizeof(offset));
		if (R_FAILED(rc)) {
			free(TIDs);
			free(buffer);
			return rc;
		}
		NacpLanguageEntry* language_data = (NacpLanguageEntry*)(uintptr_t(buffer) + offset);
		for (int32_t i = 0; i < actualAppRecordCnt; i++) {
			if (language_data[i].name[0] == 0)
				continue;
			Title title;
			title.TitleID = TIDs[i];
			title.TitleName = language_data[i].name;
			mutexLock(&TitlesAccess);
			titles.emplace_back(title);
			mutexUnlock(&TitlesAccess);
		}
		asyncValueClose(&_asyncValue);
		free(buffer);
	}
	free(TIDs);
	return rc;
}

void TitlesThread(void*) {
	getTitles(32);
}

bool saveSettings() {
	if (!(Shared -> FPSlocked) && !(Shared -> FPSlockedDocked) && !(Shared -> ZeroSync) && !SetBuffers_save && !forceSuspend_save) {
		remove(savePath);
	}
	else {
		DIR* dir = opendir("sdmc:/SaltySD/plugins/");
		if (!dir) {
			mkdir("sdmc:/SaltySD/plugins/", 777);
		}
		else closedir(dir);
		dir = opendir("sdmc:/SaltySD/plugins/FPSLocker/");
		if (!dir) {
			mkdir("sdmc:/SaltySD/plugins/FPSLocker/", 777);
		}
		else closedir(dir);
		FILE* file = fopen(savePath, "wb");
		if (file) {
			fwrite(&(Shared->FPSlocked), 1, 1, file);
			if (SetBuffers_save > 2 || (!SetBuffers_save && (Shared -> Buffers) > 2)) {
				(Shared -> ZeroSync) = 0;
			}
			fwrite(&(Shared->ZeroSync), 1, 1, file);
			fwrite(&SetBuffers_save, 1, 1, file);
			fwrite(&forceSuspend_save, 1, 1, file);
			fwrite(&(Shared->FPSlockedDocked), 1, 1, file);
			fclose(file);
		}
		else return false;
	}
	return true;


}
