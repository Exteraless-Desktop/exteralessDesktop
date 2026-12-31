// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "exteraless/ui/settings/settings_chats.h"

#include "lang_auto.h"
#include "exteraless/ui/boxes/edit_mark_box.h"
#include "exteraless/ui/components/message_preview.h"
#include "exteraless/ui/settings/exteraless_builder.h"
#include "exteraless/ui/settings/settings_exteraless_utils.h"
#include "exteraless/ui/settings/settings_main.h"
#include "exteraless/exteraless_settings.h"
#include "settings/settings_builder.h"
#include "settings/settings_common.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

#include "styles/style_exteraless_icons.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"

#include <memory>

namespace Settings {

using namespace Builder;
using namespace ExteralessBuilder;

namespace {

struct PreviewState {
	MessagePreview *widget = nullptr;
};

using ContextMenuSetter = void (ExteralessSettings::*)(ContextMenuVisibility);

[[nodiscard]] Fn<void(int)> SetContextMenuVisibility(
		ContextMenuSetter setter) {
	return [=](int index) {
		(ExteralessSettings::getInstance().*setter)(
			static_cast<ContextMenuVisibility>(index));
	};
}

void BuildStickersAndEmoji(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	builder.addSubsectionTitle(tr::lng_settings_stickers_emoji());

	exteraless.addSettingToggle({
		.id = u"exteraless/showOnlyAddedEmojisAndStickers"_q,
		.title = tr::lng_exteraless_ShowOnlyAddedEmojisAndStickers(),
		.getter = &ExteralessSettings::showOnlyAddedEmojisAndStickers,
		.setter = &ExteralessSettings::setShowOnlyAddedEmojisAndStickers,
	});

	exteraless.addSettingToggle({
		.id = u"exteraless/unlimitedRecentStickers"_q,
		.altIds = { u"exteraless/recentStickersCount"_q },
		.title = tr::lng_exteraless_SettingsUnlimitedRecentStickers(),
		.getter = &ExteralessSettings::unlimitedRecentStickers,
		.setter = &ExteralessSettings::setUnlimitedRecentStickers,
	});

	exteraless.addCollapsibleToggle({
		.id = u"exteraless/hideReactions"_q,
		.title = tr::lng_exteraless_HideReactions(),
		.checkboxes = {
			NestedEntry{
				tr::lng_exteraless_HideReactionsInChannels(tr::now),
				[] { return !ExteralessSettings::getInstance().showChannelReactions(); },
				[](bool v) { ExteralessSettings::getInstance().setShowChannelReactions(!v); }
			},
			NestedEntry{
				tr::lng_exteraless_HideReactionsInGroups(tr::now),
				[] { return !ExteralessSettings::getInstance().showGroupReactions(); },
				[](bool v) { ExteralessSettings::getInstance().setShowGroupReactions(!v); }
			},
			NestedEntry{
				tr::lng_exteraless_HideReactionsInPrivateChats(tr::now),
				[] { return !ExteralessSettings::getInstance().showPrivateChatReactions(); },
				[](bool v) { ExteralessSettings::getInstance().setShowPrivateChatReactions(!v); }
			}
		},
		.toggledWhenAll = false,
	});

	exteraless.addSectionDivider();
}

void BuildGroupsAndChannels(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	const auto settings = &ExteralessSettings::getInstance();

	builder.addSubsectionTitle(tr::lng_premium_double_limits_subtitle_channels());

	static constexpr auto kBottomButtons = std::array{
		ChannelBottomButton::Hidden,
		ChannelBottomButton::AddToNews,
		ChannelBottomButton::MuteUnmute,
		ChannelBottomButton::DiscussWithFallback,
	};
	const auto bottomButton = ranges::find(
		kBottomButtons,
		settings->channelBottomButton());
	exteraless.addChooseButton({
		.id = u"exteraless/channelBottomButton"_q,
		.altIds = { u"exteraless/bottomButton"_q },
		.title = tr::lng_exteraless_ChannelBottomButton(),
		.boxTitle = tr::lng_exteraless_ChannelBottomButton(),
		.initialSelection = int(bottomButton - kBottomButtons.begin()),
		.options = {
			tr::lng_exteraless_ChannelBottomButtonHide(tr::now),
			tr::lng_channel_add_to_news(tr::now),
			tr::lng_exteraless_ChannelBottomButtonMute(tr::now),
			tr::lng_exteraless_ChannelBottomButtonDiscuss(tr::now),
		},
		.setter = [](int index) {
			ExteralessSettings::getInstance().setChannelBottomButton(
				kBottomButtons[index]);
		},
	});

	exteraless.addSettingToggle({
		.id = u"exteraless/quickAdminShortcuts"_q,
		.title = tr::lng_exteraless_QuickAdminShortcuts(),
		.getter = &ExteralessSettings::quickAdminShortcuts,
		.setter = &ExteralessSettings::setQuickAdminShortcuts,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/disableGreetingSticker"_q,
		.title = tr::lng_exteraless_DisableGreetingSticker(),
		.getter = &ExteralessSettings::disableGreetingSticker,
		.setter = &ExteralessSettings::setDisableGreetingSticker,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/autoRunWidgets"_q,
		.title = tr::lng_exteraless_AutoRunWidgets(),
		.getter = &ExteralessSettings::autoRunWidgets,
		.setter = &ExteralessSettings::setAutoRunWidgets,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showMessageShot"_q,
		.title = tr::lng_exteraless_SettingsShowMessageShot(),
		.getter = &ExteralessSettings::showMessageShot,
		.setter = &ExteralessSettings::setShowMessageShot,
	});

	builder.addSkip();
	builder.addDividerText(tr::lng_exteraless_SettingsShowMessageShotDescription());
	builder.addSkip();
}

void BuildMarks(
		SectionBuilder &builder,
		ExteralessSectionBuilder &exteraless,
		std::shared_ptr<PreviewState> previewState) {
	const auto settings = &ExteralessSettings::getInstance();
	const auto controller = builder.controller();

	builder.addSubsectionTitle(tr::lng_settings_messages());

	builder.add([=](const WidgetContext &ctx) -> SectionBuilder::WidgetToAdd {
		auto preview = object_ptr<MessagePreview>(ctx.container, controller);
		previewState->widget = preview.data();
		return {
			.widget = std::move(preview),
			.margin = style::margins(
				0,
				st::defaultVerticalListSkip,
				0,
				st::settingsPrivacySkipTop),
		};
	});

	exteraless.addSettingToggle({
		.id = u"exteraless/replaceBottomInfoWithIcons"_q,
		.altIds = { u"exteraless/replaceEditedWithIcon"_q },
		.title = tr::lng_exteraless_ReplaceMarksWithIcons(),
		.getter = &ExteralessSettings::replaceBottomInfoWithIcons,
		.setter = &ExteralessSettings::setReplaceBottomInfoWithIcons,
	});

	builder.scope([&] {
		builder.addButton({
			.id = u"exteraless/deletedMark"_q,
			.title = tr::lng_exteraless_DeletedMarkText(),
			.st = &st::settingsButtonNoIcon,
			.label = ExteralessSettings::getInstance().deletedMarkValue(),
			.onClick = [=] {
				controller->show(Box<EditMarkBox>(
					tr::lng_exteraless_DeletedMarkText(),
					settings->deletedMark(),
					u"🧹"_q,
					[=](const QString &value) {
						ExteralessSettings::getInstance().setDeletedMark(value);
					}));
			},
		});

		builder.addButton({
			.id = u"exteraless/editedMark"_q,
			.title = tr::lng_exteraless_EditedMarkText(),
			.st = &st::settingsButtonNoIcon,
			.label = ExteralessSettings::getInstance().editedMarkValue(),
			.onClick = [=] {
				controller->show(Box<EditMarkBox>(
					tr::lng_exteraless_EditedMarkText(),
					settings->editedMark(),
					tr::lng_edited(tr::now),
					[=](const QString &value) {
						ExteralessSettings::getInstance().setEditedMark(value);
					}));
			},
		});
	}, ExteralessSettings::getInstance().replaceBottomInfoWithIconsValue()
		| rpl::map([](bool v) { return !v; }));

	exteraless.addSettingToggle({
		.id = u"exteraless/removeMessageTail"_q,
		.title = tr::lng_exteraless_RemoveMessageTail(),
		.getter = &ExteralessSettings::removeMessageTail,
		.setter = &ExteralessSettings::setRemoveMessageTail,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showForwardsCount"_q,
		.title = tr::lng_exteraless_ShowForwardsCount(),
		.getter = &ExteralessSettings::showForwardsCount,
		.setter = &ExteralessSettings::setShowForwardsCount,
	});

	exteraless.addSettingToggle({
		.id = u"exteraless/hideFastShare"_q,
		.altIds = { u"exteraless/hideShareButton"_q },
		.title = tr::lng_exteraless_HideShareButton(),
		.getter = &ExteralessSettings::hideFastShare,
		.setter = &ExteralessSettings::setHideFastShare,
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/simpleQuotesAndReplies"_q,
		.altIds = { u"exteraless/disableColorfulReplies"_q, u"exteraless/replyElements"_q },
		.title = tr::lng_exteraless_SimpleQuotesAndReplies(),
		.getter = &ExteralessSettings::simpleQuotesAndReplies,
		.setter = &ExteralessSettings::setSimpleQuotesAndReplies,
	});

	const auto semiTransparent = exteraless.addSettingToggle({
		.id = u"exteraless/semiTransparentDeletedMessages"_q,
		.altIds = { u"exteraless/translucentDeletedMessages"_q },
		.title = tr::lng_exteraless_SemiTransparentDeletedMessages(),
		.getter = &ExteralessSettings::semiTransparentDeletedMessages,
		.setter = &ExteralessSettings::setSemiTransparentDeletedMessages,
	});
	if (semiTransparent) {
		exteraless.addBetaBadge(semiTransparent);
	}

	exteraless.addSectionDivider();
}

void BuildWideMessagesMultiplier(
		SectionBuilder &builder,
		ExteralessSectionBuilder &exteraless,
		std::shared_ptr<PreviewState> previewState) {
	const auto settings = &ExteralessSettings::getInstance();

	constexpr auto kMinSize = 1.00;
	constexpr auto kStep = 0.05;

	const auto valueToIndex = [=](double value) {
		return static_cast<int>(std::round((value - kMinSize) / kStep));
	};

	const auto controller = builder.controller();
	exteraless.addSlider({
		.id = u"exteraless/messageBubbleRadius"_q,
		.title = tr::lng_exteraless_MessageBubbleRadius(),
		.steps = 17,
		.current = settings->messageBubbleRadius(),
		.indexToValue = [](int index) { return index; },
		.onChanged = [=](int index) {
			if (previewState->widget) {
				previewState->widget->setBubbleRadius(index);
			}
		},
		.onFinalChanged = [=](int index) {
			if (previewState->widget) {
				previewState->widget->setBubbleRadius(index);
			}
			ExteralessSettings::getInstance().setMessageBubbleRadius(index);
			ShowRestartPrompt(controller);
		},
		.formatLabel = [](int index) {
			return QString::number(index);
		},
	});

	exteraless.addSectionDivider();

	exteraless.addSlider({
		.id = u"exteraless/wideMultiplier"_q,
		.title = tr::lng_exteraless_SettingsWideMultiplier(),
		.steps = 61, // (4.00 - 1.00) / 0.05 + 1
		.current = valueToIndex(settings->wideMultiplier()),
		.indexToValue = [](int index) { return index; },
		.onChanged = nullptr,
		.onFinalChanged = [=](int index) {
			ExteralessSettings::getInstance().setWideMultiplier(
				kMinSize + index * kStep);
			ShowRestartPrompt(controller);
		},
		.formatLabel = [=](int index) {
			return QString::number(kMinSize + index * kStep, 'f', 2);
		},
	});

	builder.addSkip();
	builder.addDividerText(tr::lng_exteraless_SettingsWideMultiplierDescription());
	builder.addSkip();
}

void BuildContextMenuElements(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	const auto settings = &ExteralessSettings::getInstance();

	builder.addSubsectionTitle(tr::lng_exteraless_ContextMenuElementsHeader());

	const auto options = std::vector{
		tr::lng_exteraless_SettingsContextMenuItemHidden(tr::now),
		tr::lng_exteraless_SettingsContextMenuItemShown(tr::now),
		tr::lng_exteraless_SettingsContextMenuItemExtended(tr::now),
	};

	exteraless.addChooseButton({
		.id = u"exteraless/showReactionsPanelInContextMenu"_q,
		.title = tr::lng_exteraless_SettingsContextMenuReactionsPanel(),
		.boxTitle = tr::lng_exteraless_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showReactionsPanelInContextMenu()),
		.options = options,
		.setter = SetContextMenuVisibility(
			&ExteralessSettings::setShowReactionsPanelInContextMenu),
		.icon = { &st::menuIconReactions },
	});
	exteraless.addChooseButton({
		.id = u"exteraless/showViewsPanelInContextMenu"_q,
		.title = tr::lng_exteraless_SettingsContextMenuViewsPanel(),
		.boxTitle = tr::lng_exteraless_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showViewsPanelInContextMenu()),
		.options = options,
		.setter = SetContextMenuVisibility(
			&ExteralessSettings::setShowViewsPanelInContextMenu),
		.icon = { &st::menuIconShowInChat },
	});
	exteraless.addChooseButton({
		.id = u"exteraless/showHideMessageInContextMenu"_q,
		.title = tr::lng_exteraless_ContextHideMessage(),
		.boxTitle = tr::lng_exteraless_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showHideMessageInContextMenu()),
		.options = options,
		.setter = SetContextMenuVisibility(
			&ExteralessSettings::setShowHideMessageInContextMenu),
		.icon = { &st::menuIconClear },
	});
	exteraless.addChooseButton({
		.id = u"exteraless/showUserMessagesInContextMenu"_q,
		.title = tr::lng_exteraless_UserMessagesMenuText(),
		.boxTitle = tr::lng_exteraless_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showUserMessagesInContextMenu()),
		.options = options,
		.setter = SetContextMenuVisibility(
			&ExteralessSettings::setShowUserMessagesInContextMenu),
		.icon = { &st::menuIconTTL },
	});
	exteraless.addChooseButton({
		.id = u"exteraless/showMessageDetailsInContextMenu"_q,
		.title = tr::lng_exteraless_MessageDetailsPC(),
		.boxTitle = tr::lng_exteraless_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showMessageDetailsInContextMenu()),
		.options = options,
		.setter = SetContextMenuVisibility(
			&ExteralessSettings::setShowMessageDetailsInContextMenu),
		.icon = { &st::menuIconInfo },
	});
	exteraless.addChooseButton({
		.id = u"exteraless/showRepeatMessageInContextMenu"_q,
		.title = tr::lng_exteraless_RepeatMessage(),
		.boxTitle = tr::lng_exteraless_SettingsContextMenuTitle(),
		.initialSelection = static_cast<int>(settings->showRepeatMessageInContextMenu()),
		.options = options,
		.setter = SetContextMenuVisibility(
			&ExteralessSettings::setShowRepeatMessageInContextMenu),
		.icon = { &st::exteralessRepeatMenuIcon },
	});
	if (settings->filtersEnabled()) {
		exteraless.addChooseButton({
			.id = u"exteraless/showAddFilterInContextMenu"_q,
			.title = tr::lng_exteraless_RegexFilterQuickAdd(),
			.boxTitle = tr::lng_exteraless_SettingsContextMenuTitle(),
			.initialSelection = static_cast<int>(settings->showAddFilterInContextMenu()),
			.options = options,
			.setter = SetContextMenuVisibility(
				&ExteralessSettings::setShowAddFilterInContextMenu),
			.icon = { &st::menuIconAddToFolder },
		});
	}

	builder.addSkip();
	builder.addDividerText(tr::lng_exteraless_SettingsContextMenuDescription());
	builder.addSkip();
}

void BuildMessageFieldElements(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	builder.addSubsectionTitle(tr::lng_exteraless_MessageFieldElementsHeader());

	exteraless.addSettingToggle({
		.id = u"exteraless/showAttachButtonInMessageField"_q,
		.title = tr::lng_exteraless_MessageFieldElementAttach(),
		.getter = &ExteralessSettings::showAttachButtonInMessageField,
		.setter = &ExteralessSettings::setShowAttachButtonInMessageField,
		.icon = { &st::messageFieldAttachIcon },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showCommandsButtonInMessageField"_q,
		.title = tr::lng_exteraless_MessageFieldElementCommands(),
		.getter = &ExteralessSettings::showCommandsButtonInMessageField,
		.setter = &ExteralessSettings::setShowCommandsButtonInMessageField,
		.icon = { &st::messageFieldCommandsIcon },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showAutoDeleteButtonInMessageField"_q,
		.title = tr::lng_exteraless_MessageFieldElementTTL(),
		.getter = &ExteralessSettings::showAutoDeleteButtonInMessageField,
		.setter = &ExteralessSettings::setShowAutoDeleteButtonInMessageField,
		.icon = { &st::messageFieldTTLIcon },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showEmojiButtonInMessageField"_q,
		.title = tr::lng_exteraless_MessageFieldElementEmoji(),
		.getter = &ExteralessSettings::showEmojiButtonInMessageField,
		.setter = &ExteralessSettings::setShowEmojiButtonInMessageField,
		.icon = { &st::messageFieldEmojiIcon },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showMicrophoneButtonInMessageField"_q,
		.title = tr::lng_exteraless_MessageFieldElementVoice(),
		.getter = &ExteralessSettings::showMicrophoneButtonInMessageField,
		.setter = &ExteralessSettings::setShowMicrophoneButtonInMessageField,
		.icon = { &st::messageFieldVoiceIcon },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showGiftButtonInMessageField"_q,
		.title = tr::lng_profile_action_short_gift(),
		.getter = &ExteralessSettings::showGiftButtonInMessageField,
		.setter = &ExteralessSettings::setShowGiftButtonInMessageField,
		.icon = { &st::settingsButtonIconGift },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showAiEditorButtonInMessageField"_q,
		.title = tr::lng_ai_compose_title(),
		.getter = &ExteralessSettings::showAiEditorButtonInMessageField,
		.setter = &ExteralessSettings::setShowAiEditorButtonInMessageField,
		.icon = { &st::messageFieldCocoonAiIcon },
	});

	exteraless.addSectionDivider();
}

void BuildMessageFieldPopups(SectionBuilder &builder, ExteralessSectionBuilder &exteraless) {
	builder.addSubsectionTitle(tr::lng_exteraless_MessageFieldPopupsHeader());

	exteraless.addSettingToggle({
		.id = u"exteraless/showAttachPopup"_q,
		.title = tr::lng_exteraless_MessageFieldElementAttach(),
		.getter = &ExteralessSettings::showAttachPopup,
		.setter = &ExteralessSettings::setShowAttachPopup,
		.icon = { &st::messageFieldAttachIcon },
	});
	exteraless.addSettingToggle({
		.id = u"exteraless/showEmojiPopup"_q,
		.title = tr::lng_exteraless_MessageFieldElementEmoji(),
		.getter = &ExteralessSettings::showEmojiPopup,
		.setter = &ExteralessSettings::setShowEmojiPopup,
		.icon = { &st::messageFieldEmojiIcon },
	});
}

const auto kMeta = BuildHelper({
	.id = ExteralessChats::Id(),
	.parentId = ExteralessMain::Id(),
	.title = &tr::lng_exteraless_CategoryChats,
	.icon = &st::menuIconChatBubble,
}, [](SectionBuilder &builder) {
	auto exteraless = ExteralessSectionBuilder(builder);
	const auto previewState = std::make_shared<PreviewState>();

	builder.addSkip();
	BuildStickersAndEmoji(builder, exteraless);
	BuildGroupsAndChannels(builder, exteraless);
	BuildMarks(builder, exteraless, previewState);
	BuildWideMessagesMultiplier(builder, exteraless, previewState);
	BuildContextMenuElements(builder, exteraless);
	BuildMessageFieldElements(builder, exteraless);
	BuildMessageFieldPopups(builder, exteraless);
	builder.addSkip();
});

} // namespace

rpl::producer<QString> ExteralessChats::title() {
	return tr::lng_exteraless_CategoryChats();
}

ExteralessChats::ExteralessChats(
		QWidget *parent,
		not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

void ExteralessChats::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMeta.build);
	Ui::ResizeFitChild(this, content);
}

Type ExteralessChatsId() {
	return ExteralessChats::Id();
}

} // namespace Settings
