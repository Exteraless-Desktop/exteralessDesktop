// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
#include "settings/config_backup.h"

#include "core/application.h"
#include "core/core_settings.h"
#include "core/version.h"
#include "data/data_cloud_themes.h"
#include "data/data_types.h"
#include "data/data_wall_paper.h"
#include "platform/platform_specific.h"
#include "settings.h"
#include "storage/localstorage.h"
#include "ui/power_saving.h"
#include "window/themes/window_theme.h"

#include <QtCore/QBuffer>
#include <QtCore/QFile>
#include <QtCore/QSaveFile>
#include <QtGui/QImage>

#include <utility>
#include <vector>

// Exteraless includes
#include "exteraless/exteraless_settings.h"



using json = nlohmann::json;

namespace {

constexpr auto kFormat = "exteraless-config";
constexpr auto kVersion = 1;

[[nodiscard]] QString ToBase64(const QByteArray &data) {
	return QString::fromLatin1(data.toBase64());
}

[[nodiscard]] QByteArray FromBase64(const std::string &data) {
	return QByteArray::fromBase64(QByteArray(data.data(), int(data.size())));
}

template <typename Type>
[[nodiscard]] Type ValueOr(
		const json &j,
		const char *key,
		const Type &fallback) {
	const auto i = j.find(key);
	if (i == j.end()) {
		return fallback;
	}
	try {
		return i->get<Type>();
	} catch (...) {
		return fallback;
	}
}

[[nodiscard]] QByteArray Base64Field(const json &j, const char *key) {
	const auto i = j.find(key);
	if (i == j.end() || !i->is_string()) {
		return {};
	}
	try {
		return FromBase64(i->get<std::string>());
	} catch (...) {
		return {};
	}
}

[[nodiscard]] QString StringField(const json &j, const char *key) {
	return QString::fromStdString(ValueOr(j, key, std::string()));
}

[[nodiscard]] QString ColorToString(const QColor &color) {
	return color.isValid() ? color.name(QColor::HexArgb) : QString();
}

[[nodiscard]] std::optional<QColor> ParseColor(const json &j) {
	if (!j.is_string()) {
		return std::nullopt;
	}
	const auto color = QColor(QString::fromStdString(j.get<std::string>()));
	return color.isValid() ? std::make_optional(color) : std::nullopt;
}

[[nodiscard]] json CloudThemeToJson(const Data::CloudTheme &cloud) {
	auto settings = json::array();
	for (const auto &[type, entry] : cloud.settings) {
		auto colors = json::array();
		for (const auto &color : entry.outgoingMessagesColors) {
			colors.push_back(ColorToString(color));
		}
		auto item = json{
			{ "type", int(type) },
			{ "accentColor", ColorToString(entry.accentColor) },
			{ "outgoingMessagesColors", std::move(colors) },
		};
		if (entry.outgoingAccentColor) {
			item["outgoingAccentColor"] = ColorToString(
				*entry.outgoingAccentColor);
		}
		if (entry.paper) {
			item["paper"] = ToBase64(entry.paper->serialize()).toStdString();
		}
		settings.push_back(std::move(item));
	}
	return json{
		{ "id", cloud.id },
		{ "accessHash", cloud.accessHash },
		{ "slug", cloud.slug.toStdString() },
		{ "title", cloud.title.toStdString() },
		{ "documentId", cloud.documentId },
		{ "createdBy", cloud.createdBy.bare },
		{ "emoticon", cloud.emoticon.toStdString() },
		{ "settings", std::move(settings) },
	};
}

[[nodiscard]] bool ParseCloudTheme(
		const json &j,
		Data::CloudTheme *out) {
	if (!j.is_object()) {
		return false;
	}
	out->id = ValueOr<quint64>(j, "id", 0);
	out->accessHash = ValueOr<quint64>(j, "accessHash", 0);
	out->slug = StringField(j, "slug");
	out->title = StringField(j, "title");
	out->documentId = ValueOr<quint64>(j, "documentId", 0);
	out->createdBy = UserId(ValueOr<quint64>(j, "createdBy", 0));
	out->emoticon = StringField(j, "emoticon");

	const auto settings = j.find("settings");
	if (settings != j.end() && settings->is_array()) {
		for (const auto &item : *settings) {
			if (!item.is_object()) {
				return false;
			}
			const auto type = ValueOr<int>(item, "type", -1);
			if (type != int(Data::CloudThemeType::Dark)
				&& type != int(Data::CloudThemeType::Light)) {
				return false;
			}
			auto entry = Data::CloudTheme::Settings();
			const auto accent = item.find("accentColor");
			if (accent != item.end()) {
				const auto color = ParseColor(*accent);
				if (!color) {
					return false;
				}
				entry.accentColor = *color;
			}
			const auto outgoing = item.find("outgoingAccentColor");
			if (outgoing != item.end()) {
				const auto color = ParseColor(*outgoing);
				if (!color) {
					return false;
				}
				entry.outgoingAccentColor = *color;
			}
			const auto colors = item.find("outgoingMessagesColors");
			if (colors != item.end() && colors->is_array()) {
				for (const auto &raw : *colors) {
					const auto color = ParseColor(raw);
					if (!color) {
						return false;
					}
					entry.outgoingMessagesColors.push_back(*color);
				}
			}
			const auto paper = item.find("paper");
			if (paper != item.end() && paper->is_string()) {
				const auto bytes = FromBase64(paper->get<std::string>());
				const auto parsed = Data::WallPaper::FromSerialized(bytes);
				if (!parsed) {
					return false;
				}
				entry.paper = *parsed;
			}
			out->settings.emplace(
				static_cast<Data::CloudThemeType>(type),
				std::move(entry));
		}
	}
	return true;
}

[[nodiscard]] json ThemeToJson() {
	const auto nightMode = Window::Theme::IsNightMode();
	const auto saved = Local::readThemeAfterSwitch();
	auto cloudJson = CloudThemeToJson(saved.object.cloud);
	return json{
		{ "nightMode", nightMode },
		{ "object", json{
			{ "pathRelative", saved.object.pathRelative.toStdString() },
			{ "pathAbsolute", saved.object.pathAbsolute.toStdString() },
			{ "content", ToBase64(saved.object.content).toStdString() },
			{ "cloud", std::move(cloudJson) },
		} },
		{ "cache", json{
			{ "colors", ToBase64(saved.cache.colors).toStdString() },
			{ "background",
				ToBase64(saved.cache.background).toStdString() },
			{ "tiled", saved.cache.tiled },
			{ "paletteChecksum", saved.cache.paletteChecksum },
			{ "contentChecksum", saved.cache.contentChecksum },
		} },
	};
}

[[nodiscard]] bool ParseTheme(
		const json &j,
		Window::Theme::Saved *saved,
		bool *nightMode) {
	if (!j.is_object()) {
		return false;
	}
	*nightMode = ValueOr(j, "nightMode", false);
	const auto object = j.find("object");
	const auto cache = j.find("cache");
	if (object == j.end() || !object->is_object()
		|| cache == j.end() || !cache->is_object()) {
		return false;
	}
	saved->object.pathRelative = StringField(*object, "pathRelative");
	saved->object.pathAbsolute = StringField(*object, "pathAbsolute");
	saved->object.content = Base64Field(*object, "content");
	const auto cloud = object->find("cloud");
	if (cloud != object->end()
		&& !ParseCloudTheme(*cloud, &saved->object.cloud)) {
		return false;
	}
	saved->cache.colors = Base64Field(*cache, "colors");
	saved->cache.background = Base64Field(*cache, "background");
	saved->cache.tiled = ValueOr(*cache, "tiled", false);
	saved->cache.paletteChecksum = ValueOr<int>(
		*cache,
		"paletteChecksum",
		0);
	saved->cache.contentChecksum = ValueOr<int>(
		*cache,
		"contentChecksum",
		0);
	return true;
}

[[nodiscard]] json BackgroundToJson() {
	const auto background = Window::Theme::Background();
	const auto &paper = background->paper();
	const auto noImage = Data::IsThemeWallPaper(paper)
		|| Data::IsDefaultWallPaper(paper);
	auto imageBytes = QByteArray();
	if (!noImage && !background->originalImage().isNull()) {
		const auto image = background->originalImage();
		auto buffer = QBuffer(&imageBytes);
		buffer.open(QIODevice::WriteOnly);
		image.save(&buffer, "PNG");
	}
	return json{
		{ "paper", ToBase64(paper.serialize()).toStdString() },
		{ "image", ToBase64(imageBytes).toStdString() },
		{ "tileDay", background->tileDay() },
		{ "tileNight", background->tileNight() },
	};
}

struct BackgroundData {
	Data::WallPaper paper = Data::DefaultWallPaper();
	QImage image;
	bool tileDay = false;
	bool tileNight = false;
};

[[nodiscard]] bool ParseBackground(const json &j, BackgroundData *out) {
	if (!j.is_object()) {
		return false;
	}
	const auto paperBytes = Base64Field(j, "paper");
	const auto paper = Data::WallPaper::FromSerialized(paperBytes);
	if (!paper) {
		return false;
	}
	out->paper = *paper;
	const auto imageBytes = Base64Field(j, "image");
	if (!imageBytes.isEmpty()
		&& !out->image.loadFromData(imageBytes, "PNG")) {
		return false;
	}
	out->tileDay = ValueOr(j, "tileDay", false);
	out->tileNight = ValueOr(j, "tileNight", false);
	return true;
}

[[nodiscard]] json BasicToJson() {
	return json{
		{ "autoStart", cAutoStart() },
		{ "startMinimized", cStartMinimized() },
		{ "sendToMenu", cSendToMenu() },
		{ "autoUpdate", cAutoUpdate() },
		{ "configScale", cConfigScale() },
		{ "dialogLastPath", cDialogLastPath().toStdString() },
		{ "powerSaving", PowerSaving::Current().value() },
	};
}

struct BasicData {
	bool autoStart = false;
	bool startMinimized = false;
	bool sendToMenu = false;
	bool autoUpdate = false;
	int configScale = 0;
	QString dialogLastPath;
	quint32 powerSaving = 0;
};

[[nodiscard]] bool ParseBasic(const json &j, BasicData *out) {
	if (!j.is_object()) {
		return false;
	}
	out->autoStart = ValueOr(j, "autoStart", false);
	out->startMinimized = ValueOr(j, "startMinimized", false);
	out->sendToMenu = ValueOr(j, "sendToMenu", false);
	out->autoUpdate = ValueOr(j, "autoUpdate", false);
	out->configScale = ValueOr(j, "configScale", 0);
	out->dialogLastPath = StringField(j, "dialogLastPath");
	out->powerSaving = ValueOr<quint32>(j, "powerSaving", 0);
	return true;
}

} // namespace

namespace ConfigBackup {

bool SaveToFile(const QString &path, QString *error) {
	const auto settings = &ExteralessSettings::getInstance();
	const auto config = json{
		{ "format", kFormat },
		{ "version", kVersion },
		{ "appVersion", AppVersion },
		{ "exteralessSettings", json(*settings) },
		{ "coreSettings",
			ToBase64(Core::App().settings().serialize()).toStdString() },
		{ "basic", BasicToJson() },
		{ "theme", ThemeToJson() },
		{ "background", BackgroundToJson() },
	};
	const auto bytes = config.dump(4, ' ', false, json::error_handler_t::replace);
	auto file = QSaveFile(path);
	if (!file.open(QIODevice::WriteOnly)) {
		if (error) {
			*error = file.errorString();
		}
		return false;
	}
	file.write(bytes.data(), qint64(bytes.size()));
	if (!file.commit()) {
		if (error) {
			*error = file.errorString();
		}
		return false;
	}
	return true;
}

bool LoadFromFile(const QString &path, QString *error) {
	auto file = QFile(path);
	if (!file.open(QIODevice::ReadOnly)) {
		if (error) {
			*error = file.errorString();
		}
		return false;
	}
	const auto bytes = file.readAll();
	const auto root = json::parse(
		bytes.cbegin(),
		bytes.cend(),
		nullptr,
		false);
	const auto fail = [&](const QString &message) {
		if (error) {
			*error = message;
		}
		return false;
	};
	if (!root.is_object()
		|| ValueOr(root, "format", std::string()) != kFormat) {
		return fail(u"Not an Exteraless config file."_q);
	}
	if (ValueOr(root, "version", 0) != kVersion) {
		return fail(u"Unsupported config version."_q);
	}
	const auto exteraless = root.find("exteralessSettings");
	const auto core = root.find("coreSettings");
	const auto basic = root.find("basic");
	const auto theme = root.find("theme");
	const auto background = root.find("background");
	if (exteraless == root.end() || !exteraless->is_object()
		|| core == root.end() || !core->is_string()
		|| basic == root.end()
		|| theme == root.end()
		|| background == root.end()) {
		return fail(u"Config file is incomplete."_q);
	}
	const auto coreBytes = Base64Field(root, "coreSettings");
	if (coreBytes.isEmpty()) {
		return fail(u"Config core settings are broken."_q);
	}
	auto themeData = Window::Theme::Saved();
	auto nightMode = false;
	if (!ParseTheme(*theme, &themeData, &nightMode)) {
		return fail(u"Config theme is broken."_q);
	}
	auto backgroundData = BackgroundData();
	if (!ParseBackground(*background, &backgroundData)) {
		return fail(u"Config background is broken."_q);
	}
	auto basicData = BasicData();
	if (!ParseBasic(*basic, &basicData)) {
		return fail(u"Config basic settings are broken."_q);
	}

	const auto writerVersion = ValueOr(root, "appVersion", AppVersion);
	Core::App().settings().addFromSerialized(coreBytes, writerVersion);
	from_json(*exteraless, ExteralessSettings::getInstance());
	ExteralessSettings::getInstance().validate();
	ExteralessSettings::getInstance().save();

	cSetAutoStart(basicData.autoStart);
	if (Platform::AutostartSupported()) {
		Platform::AutostartToggle(basicData.autoStart);
	}
	cSetStartMinimized(basicData.startMinimized);
	cSetSendToMenu(basicData.sendToMenu);
	cSetAutoUpdate(basicData.autoUpdate);
	SetScaleChecked(basicData.configScale);
	cSetDialogLastPath(basicData.dialogLastPath);
	PowerSaving::Set(PowerSaving::Flags::from_raw(basicData.powerSaving));

	const auto cb = Window::Theme::Background();
	cb->setTileDayValue(backgroundData.tileDay);
	cb->setTileNightValue(backgroundData.tileNight);
	Window::Theme::SetNightModeValue(nightMode);
	Local::writeTheme(themeData);
	Local::writeBackground(backgroundData.paper, backgroundData.image);
	Local::writeSettings();
	return true;
}

} // namespace ConfigBackup
