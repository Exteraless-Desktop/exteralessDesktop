// This is the source code of Exteraless Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "exteraless/ui/utils/exteraless_profile_values.h"

#include "exteraless/exteraless_settings.h"
#include "exteraless/utils/telegram_helpers.h"
#include "data/data_peer.h"
#include "lang/lang_text_entity.h"

namespace {

constexpr auto kMaxChannelId = -1000000000000;

} // namespace

QString IDString(not_null<PeerData*> peer) {
	auto resultId = QString::number(getBareID(peer));

	const auto &settings = ExteralessSettings::getInstance();
	if (settings.showPeerId() == PeerIdDisplay::BotApi) {
		if (peer->isChannel()) {
			resultId = QString::number(
				peerToChannel(peer->id).bare - kMaxChannelId).prepend('-');
		} else if (peer->isChat()) {
			resultId.prepend('-');
		}
	}

	return resultId;
}

QString IDString(MsgId topicRootId) {
	return QString::number(topicRootId.bare);
}

rpl::producer<TextWithEntities> IDValue(not_null<PeerData*> peer) {
	return ExteralessSettings::getInstance().showPeerIdValue(
	) | rpl::map([=](PeerIdDisplay display) {
		return (display == PeerIdDisplay::Hidden)
			? tr::marked()
			: tr::marked(IDString(peer));
	});
}

rpl::producer<TextWithEntities> IDValue(MsgId topicRootId) {
	return ExteralessSettings::getInstance().showPeerIdValue(
	) | rpl::map([=](PeerIdDisplay display) {
		return (display == PeerIdDisplay::Hidden)
			? tr::marked()
			: tr::marked(IDString(topicRootId));
	});
}
