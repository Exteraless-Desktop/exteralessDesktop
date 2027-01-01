// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "exteraless/ui/settings/settings_main.h"

#include "lang_auto.h"
#include "exteraless/ui/settings/settings_appearance.h"
#include "exteraless/ui/settings/settings_exteraless.h"
#include "exteraless/ui/settings/settings_chats.h"
#include "exteraless/ui/settings/settings_filters.h"
#include "exteraless/ui/settings/settings_general.h"
#include "exteraless/ui/settings/settings_other.h"
#include "exteraless/ui/exteraless_logo.h"
#include "exteraless/exteraless_settings.h"
#include "core/version.h"
#include "data/data_chat_participant_status.h"
#include "settings/sections/settings_main.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/vertical_layout.h"
#include "ui/painter.h"
#include "window/window_session_controller.h"
#include "window/window_session_controller_link_info.h"

#include "styles/style_exteraless_settings.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

#include <QDesktopServices>

namespace Settings {

using namespace Builder;

namespace {

void BuildLogo(SectionBuilder &builder) {
	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		auto logo = object_ptr<Ui::RpWidget>(ctx.container);
		const auto logoRaw = logo.data();
		logoRaw->resize(
			st::settingsCloudPasswordIconSize,
			st::settingsCloudPasswordIconSize);
		logoRaw->setNaturalWidth(st::settingsCloudPasswordIconSize);
		logoRaw->paintRequest(
		) | rpl::on_next([=] {
			auto p = QPainter(logoRaw);
			const auto image = ExteralessAssets::currentAppLogoPad();
			if (!image.isNull()) {
				const auto size = st::settingsCloudPasswordIconSize;
				const auto scaled = image.scaled(
					size * style::DevicePixelRatio(),
					size * style::DevicePixelRatio(),
					Qt::KeepAspectRatio,
					Qt::SmoothTransformation);
				p.drawImage(QRect(0, 0, size, size), scaled);
			}
		}, logoRaw->lifetime());
		return { .widget = std::move(logo), .align = style::al_top };
	});
}

void BuildVersionInfo(SectionBuilder &builder) {
	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<Ui::FlatLabel>(
				ctx.container,
				rpl::single(
					u"Exteraless Desktop v"_q
						+ QString::fromLatin1(AppVersionStr)),
				st::boxTitle),
			.align = style::al_top,
		};
	});

	builder.addSkip();

	builder.add([](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		return {
			.widget = object_ptr<Ui::FlatLabel>(
				ctx.container,
				tr::lng_exteraless_SettingsDescription(),
				st::centeredBoxLabel),
			.align = style::al_top,
		};
	});
}

void BuildCategories(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSkip();
	builder.addSkip();
	builder.addSkip();
	builder.addDivider();
	builder.addSkip();

	builder.addSubsectionTitle(tr::lng_exteraless_CategoriesHeader());

	builder.addSectionButton({
		.title = rpl::single(u"Exteraless"_q),
		.targetSection = ExteralessGhost::Id(),
		.icon = { &st::menuIconGroupReactions },
	});
	builder.addSectionButton({
		.title = tr::lng_exteraless_CategoryFilters(),
		.targetSection = ExteralessFilters::Id(),
		.icon = { &st::menuIconTagFilter },
	});
	builder.addSectionButton({
		.title = tr::lng_exteraless_CategoryGeneral(),
		.targetSection = ExteralessGeneral::Id(),
		.icon = { &st::menuIconShowAll },
	});
	builder.addSectionButton({
		.title = tr::lng_exteraless_CategoryAppearance(),
		.targetSection = ExteralessAppearance::Id(),
		.icon = { &st::menuIconPalette },
	});
	builder.addSectionButton({
		.title = tr::lng_exteraless_CategoryChats(),
		.targetSection = ExteralessChats::Id(),
		.icon = { &st::menuIconChatBubble },
	});
	builder.addSectionButton({
		.title = tr::lng_exteraless_CategoryOther(),
		.targetSection = ExteralessOther::Id(),
		.icon = { &st::menuIconFave },
	});
}

void BuildLinks(SectionBuilder &builder) {
	builder.addSkip();
	builder.addDivider();
	builder.addSkip();

	builder.addSubsectionTitle(tr::lng_exteraless_LinksHeader());


	builder.addButton({
		.id = u"exteraless/website"_q,
		.title = rpl::single(u"Source code"_q),
		.icon = { &st::menuIconChannel },
		.label = rpl::single(u"github.com/Exteraless-Desktop/exteralessDesktop"_q),
		.onClick = [=] {
			QDesktopServices::openUrl(
				QUrl(u"https://github.com/Exteraless-Desktop/exteralessDesktop"_q));
		},
	});

	builder.addSkip();
}

const auto kMeta = BuildHelper({
	.id = ExteralessMain::Id(),
	.parentId = MainId(),
	.title = &tr::lng_exteraless_Preferences,
	.icon = &st::menuIconPremium,
}, [](SectionBuilder &builder) {
	BuildLogo(builder);
	builder.addSkip();
	BuildVersionInfo(builder);
	BuildCategories(builder);
	BuildLinks(builder);
});

} // namespace

rpl::producer<QString> ExteralessMain::title() {
	return rpl::single(QString());
}

ExteralessMain::ExteralessMain(
		QWidget *parent,
		not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void ExteralessMain::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type ExteralessMainId() {
	return ExteralessMain::Id();
}

} // namespace Settings
