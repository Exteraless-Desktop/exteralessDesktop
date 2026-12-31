// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "exteraless/ui/settings/settings_filters.h"

#include "lang_auto.h"
#include "exteraless/data/exteraless_database.h"
#include "exteraless/features/filters/filters_cache_controller.h"
#include "exteraless/ui/boxes/import_filters_box.h"
#include "exteraless/ui/settings/filters/per_dialog_filter.h"
#include "exteraless/ui/settings/filters/settings_filters_list.h"
#include "exteraless/ui/settings/exteraless_builder.h"
#include "exteraless/ui/settings/settings_main.h"
#include "exteraless/utils/telegram_helpers.h"
#include "exteraless/exteraless_settings.h"
#include "boxes/abstract_box.h"
#include "boxes/peer_list_box.h"
#include "core/application.h"
#include "inline_bots/bot_attach_web_view.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "ui/boxes/confirm_box.h"
#include "ui/widgets/menu/menu_add_action_callback.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"
#include "ui/vertical_list.h"
#include "window/window_controller.h"
#include "window/window_peer_menu.h"
#include "window/window_session_controller.h"

#include "styles/style_exteraless_icons.h"
#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

namespace Settings {

using namespace Builder;
using namespace ExteralessBuilder;

namespace {

void BuildFiltersSettings(SectionBuilder &builder) {
	const auto settings = &ExteralessSettings::getInstance();

	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_exteraless_RegexFilters());

	const auto enabledButton = builder.addButton({
		.id = u"exteraless/filtersEnabled"_q,
		.title = tr::lng_exteraless_RegexFiltersEnable(),
		.st = &st::settingsButtonNoIcon,
		.toggled = rpl::single(settings->filtersEnabled()),
	});
	if (enabledButton) {
		enabledButton->toggledValue(
		) | rpl::filter([=](bool enabled) {
			return (enabled != settings->filtersEnabled());
		}) | on_next([=](bool enabled) {
			ExteralessSettings::getInstance().setFiltersEnabled(enabled);
			FiltersCacheController::rebuildCache();
			FiltersCacheController::fireUpdate();
		}, enabledButton->lifetime());
	}

	const auto sharedButton = builder.addButton({
		.id = u"exteraless/filtersEnabledInChats"_q,
		.altIds = { u"exteraless/filtersInChats"_q },
		.title = tr::lng_exteraless_RegexFiltersEnableSharedInChats(),
		.st = &st::settingsButtonNoIcon,
		.toggled = rpl::single(settings->filtersEnabledInChats()),
	});
	if (sharedButton) {
		sharedButton->toggledValue(
		) | rpl::filter([=](bool enabled) {
			return (enabled != settings->filtersEnabledInChats());
		}) | on_next([=](bool enabled) {
			ExteralessSettings::getInstance().setFiltersEnabledInChats(enabled);
			FiltersCacheController::rebuildCache();
			FiltersCacheController::fireUpdate();
		}, sharedButton->lifetime());
	}

	const auto blockedButton = builder.addButton({
		.id = u"exteraless/hideFromBlocked"_q,
		.title = tr::lng_exteraless_FiltersHideFromBlocked(),
		.st = &st::settingsButtonNoIcon,
		.toggled = rpl::single(settings->hideFromBlocked()),
	});
	if (blockedButton) {
		blockedButton->toggledValue(
		) | rpl::filter([=](bool enabled) {
			return (enabled != settings->hideFromBlocked());
		}) | on_next([=](bool enabled) {
			ExteralessSettings::getInstance().setHideFromBlocked(enabled);
			FiltersCacheController::rebuildCache();
			FiltersCacheController::fireUpdate();
		}, blockedButton->lifetime());
	}

	builder.addSkip();
}

void BuildShared(SectionBuilder &builder) {
	builder.addDivider();
	builder.addSkip();

	const auto controller = builder.controller();
	builder.addButton({
		.id = u"exteraless/sharedFilters"_q,
		.title = tr::lng_exteraless_RegexFiltersShared(),
		.st = &st::settingsButtonNoIcon,
		.onClick = [=] {
			controller->dialogId = std::nullopt;
			controller->showExclude = false;
			controller->shadowBan = false;
			controller->showSettings(ExteralessFiltersList::Id());
		},
	});
}

void BuildShadowBan(SectionBuilder &builder) {
	const auto controller = builder.controller();

	builder.addButton({
		.id = u"exteraless/shadowBanIds"_q,
		.altIds = { u"exteraless/shadowBanList"_q },
		.title = tr::lng_exteraless_FiltersShadowBan(),
		.st = &st::settingsButtonNoIcon,
		.onClick = [=] {
			controller->dialogId = std::nullopt;
			controller->showExclude = false;
			controller->shadowBan = true;
			controller->showSettings(ExteralessFiltersList::Id());
		},
	});
}

void BuildPerDialog(SectionBuilder &builder) {
	builder.add([](const BuildContext &ctx) {
		v::match(ctx, [&](const WidgetContext &wctx) {
			if (!ExteralessDatabase::hasPerDialogFilters()) {
				return;
			}

			const auto container = wctx.container;
			const auto controller = wctx.controller;

			AddSkip(container);
			AddDivider(container);

			const auto ctrl = container->lifetime(
			).make_state<PerDialogFiltersListController>(
				&controller->session(),
				controller);

			auto list = object_ptr<Ui::PaddingWrap<PeerListContent>>(
				container,
				object_ptr<PeerListContent>(
					container,
					ctrl),
				QMargins(
					0,
					-st::peerListBox.padding.top(),
					0,
					-st::peerListBox.padding.bottom()));
			AddSkip(container);
			const auto content = container->add(std::move(list));
			AddSkip(container);
			const auto delegate = container->lifetime(
			).make_state<PeerListContentDelegateSimple>();
			delegate->setContent(content->entity());
			ctrl->setDelegate(delegate);
		}, [&](const SearchContext &) {
		});
	});
}

const auto kMeta = BuildHelper({
	.id = ExteralessFilters::Id(),
	.parentId = ExteralessMain::Id(),
	.title = &tr::lng_exteraless_CategoryFilters,
	.icon = &st::menuIconTagFilter,
}, [](SectionBuilder &builder) {
	BuildFiltersSettings(builder);
	BuildShared(builder);
	BuildShadowBan(builder);
	BuildPerDialog(builder);
});

} // namespace

rpl::producer<QString> ExteralessFilters::title() {
	return tr::lng_exteraless_CategoryFilters();
}

void ExteralessFilters::fillTopBarMenu(const Ui::Menu::MenuCallback &addAction) {
	const auto controller = this->controller();
	addAction(
		tr::lng_exteraless_FiltersMenuSelectChat(tr::now),
		[=] {
			auto types = InlineBots::PeerTypes();
			types |= InlineBots::PeerType::Bot;
			types |= InlineBots::PeerType::Group;
			types |= InlineBots::PeerType::Broadcast;

			Window::ShowChooseRecipientBox(
				controller,
				[=](not_null<Data::Thread*> thread) {
					const auto peer = thread->peer();
					controller->dialogId = getDialogIdFromPeer(peer);
					controller->showExclude = true;
					controller->shadowBan = false;
					controller->showSettings(ExteralessFiltersList::Id());
					return true;
				},
				tr::lng_exteraless_FiltersMenuSelectChat(),
				nullptr,
				types);
		},
		&st::menuIconSearch);
	addAction({ .isSeparator = true });
	addAction(
		tr::lng_exteraless_FiltersMenuImport(tr::now),
		[=] {
			controller->show(Box(Ui::FillImportFiltersBox, true));
		},
		&st::menuIconArchive);
	if (ExteralessDatabase::hasFilters()) {
		addAction(
			tr::lng_exteraless_FiltersMenuExport(tr::now),
			[=] {
				controller->show(Box(Ui::FillImportFiltersBox, false));
			},
			&st::menuIconUnarchive);
	}
	addAction({ .isSeparator = true });
	addAction({
		.text = tr::lng_exteraless_FiltersMenuClear(tr::now),
		.handler = [=] {
			const auto callback = [=](Fn<void()> &&close) {
				ExteralessDatabase::deleteAllFilters();
				ExteralessDatabase::deleteAllExclusions();
				FiltersCacheController::rebuildCache();
				FiltersCacheController::fireUpdate();
				close();
			};
			controller->show(Ui::MakeConfirmBox({
				.text = tr::lng_exteraless_FiltersClearPopupText(),
				.confirmed = callback,
				.confirmText = tr::lng_exteraless_FiltersClearPopupActionText(),
				.confirmStyle = &st::attentionBoxButton,
			}));
		},
		.icon = &st::menuIconClearAttention,
		.isAttention = true,
	});
}

ExteralessFilters::ExteralessFilters(
		QWidget *parent,
		not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void ExteralessFilters::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type ExteralessFiltersId() {
	return ExteralessFilters::Id();
}

} // namespace Settings
