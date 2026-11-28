/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*
 *      This is the main include header for the gucefPATCHER library.
 *      It is part of a framework called GUCEF.
 *      The library publishes product releases as signed manifests and content addressed blobs,
 *      and installs, verifies and repairs them: planning, transfer, journaled apply, install
 *      state and health gating.
 */

#ifndef GUCEF_PATCHER_H
#define GUCEF_PATCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus

#ifndef GUCEF_PATCHER_ETYPES_H
#include "gucefPATCHER_ETypes.h"
#define GUCEF_PATCHER_ETYPES_H
#endif /* GUCEF_PATCHER_ETYPES_H ? */

#ifndef GUCEF_PATCHER_CONFIG_H
#include "gucefPATCHER_config.h"
#define GUCEF_PATCHER_CONFIG_H
#endif /* GUCEF_PATCHER_CONFIG_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

#ifndef GUCEF_PATCHER_CAPPLYJOURNAL_H
#include "gucefPATCHER_CApplyJournal.h"
#define GUCEF_PATCHER_CAPPLYJOURNAL_H
#endif /* GUCEF_PATCHER_CAPPLYJOURNAL_H ? */

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CEXTERNALINSTALL_H
#include "gucefPATCHER_CExternalInstall.h"
#define GUCEF_PATCHER_CEXTERNALINSTALL_H
#endif /* GUCEF_PATCHER_CEXTERNALINSTALL_H ? */

#ifndef GUCEF_PATCHER_CHEALTHGATE_H
#include "gucefPATCHER_CHealthGate.h"
#define GUCEF_PATCHER_CHEALTHGATE_H
#endif /* GUCEF_PATCHER_CHEALTHGATE_H ? */

#ifndef GUCEF_PATCHER_CHEALTHPROBEALWAYS_H
#include "gucefPATCHER_CHealthProbeAlways.h"
#define GUCEF_PATCHER_CHEALTHPROBEALWAYS_H
#endif /* GUCEF_PATCHER_CHEALTHPROBEALWAYS_H ? */

#ifndef GUCEF_PATCHER_CHEALTHPROBEFILE_H
#include "gucefPATCHER_CHealthProbeFile.h"
#define GUCEF_PATCHER_CHEALTHPROBEFILE_H
#endif /* GUCEF_PATCHER_CHEALTHPROBEFILE_H ? */

#ifndef GUCEF_PATCHER_CHEALTHPROBEPROCESS_H
#include "gucefPATCHER_CHealthProbeProcess.h"
#define GUCEF_PATCHER_CHEALTHPROBEPROCESS_H
#endif /* GUCEF_PATCHER_CHEALTHPROBEPROCESS_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSCANNER_H
#include "gucefPATCHER_CInstallScanner.h"
#define GUCEF_PATCHER_CINSTALLSCANNER_H
#endif /* GUCEF_PATCHER_CINSTALLSCANNER_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATE_H
#include "gucefPATCHER_CInstallState.h"
#define GUCEF_PATCHER_CINSTALLSTATE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATE_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENT_H
#include "gucefPATCHER_CKeyStatement.h"
#define GUCEF_PATCHER_CKEYSTATEMENT_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENT_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#include "gucefPATCHER_CKeyStatementResolver.h"
#define GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTRESOLVER_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#include "gucefPATCHER_CKeyStatementStore.h"
#define GUCEF_PATCHER_CKEYSTATEMENTSTORE_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENTSTORE_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATER_H
#include "gucefPATCHER_CProductUpdater.h"
#define GUCEF_PATCHER_CPRODUCTUPDATER_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATER_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H
#include "gucefPATCHER_CProductUpdaterEvents.h"
#define GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATEREVENTS_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H
#include "gucefPATCHER_CProductUpdaterSettings.h"
#define GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATERSETTINGS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#ifndef GUCEF_PATCHER_CRELEASECOMPONENT_H
#include "gucefPATCHER_CReleaseComponent.h"
#define GUCEF_PATCHER_CRELEASECOMPONENT_H
#endif /* GUCEF_PATCHER_CRELEASECOMPONENT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPACKDELTA_H
#include "gucefPATCHER_CReleasePackDelta.h"
#define GUCEF_PATCHER_CRELEASEPACKDELTA_H
#endif /* GUCEF_PATCHER_CRELEASEPACKDELTA_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPACK_H
#include "gucefPATCHER_CReleasePack.h"
#define GUCEF_PATCHER_CRELEASEPACK_H
#endif /* GUCEF_PATCHER_CRELEASEPACK_H ? */

#ifndef GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H
#include "gucefPATCHER_CContentUpdateOutcome.h"
#define GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H ? */

#ifndef GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H
#include "gucefPATCHER_IContentUpdateStrategy.h"
#define GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H
#endif /* GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H ? */

#ifndef GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#include "gucefPATCHER_CContentUpdateRegistry.h"
#define GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H ? */

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#include "gucefPATCHER_CGupPackContentUpdateSettings.h"
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H ? */

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H
#include "gucefPATCHER_CGupPackContentUpdateStrategy.h"
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H
#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTASETTINGS_H
#include "gucefPATCHER_CPackDeltaSettings.h"
#define GUCEF_PATCHER_CPACKDELTASETTINGS_H
#endif /* GUCEF_PATCHER_CPACKDELTASETTINGS_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTAPLANNER_H
#include "gucefPATCHER_CPackDeltaPlanner.h"
#define GUCEF_PATCHER_CPACKDELTAPLANNER_H
#endif /* GUCEF_PATCHER_CPACKDELTAPLANNER_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTASTAGE_H
#include "gucefPATCHER_CPackDeltaStage.h"
#define GUCEF_PATCHER_CPACKDELTASTAGE_H
#endif /* GUCEF_PATCHER_CPACKDELTASTAGE_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PATCHER_CRELEASEFILEENTRY_H
#include "gucefPATCHER_CReleaseFileEntry.h"
#define GUCEF_PATCHER_CRELEASEFILEENTRY_H
#endif /* GUCEF_PATCHER_CRELEASEFILEENTRY_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#include "gucefPATCHER_CReleasePlanner.h"
#define GUCEF_PATCHER_CRELEASEPLANNER_H
#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPROMOTER_H
#include "gucefPATCHER_CReleasePromoter.h"
#define GUCEF_PATCHER_CRELEASEPROMOTER_H
#endif /* GUCEF_PATCHER_CRELEASEPROMOTER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHJOB_H
#include "gucefPATCHER_CReleasePublishJob.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHJOB_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHJOB_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H
#include "gucefPATCHER_CReleasePublishProgress.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H
#include "gucefPATCHER_CReleasePublishResult.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHRESULT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHER_H
#include "gucefPATCHER_CReleasePublisher.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHER_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHER_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H
#include "gucefPATCHER_CReleasePublisherSettings.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEREPOSITORY_H
#include "gucefPATCHER_CReleaseRepository.h"
#define GUCEF_PATCHER_CRELEASEREPOSITORY_H
#endif /* GUCEF_PATCHER_CRELEASEREPOSITORY_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#ifndef GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#include "gucefPATCHER_CReleaseValidationReport.h"
#define GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H
#endif /* GUCEF_PATCHER_CRELEASEVALIDATIONREPORT_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYPRUNER_H
#include "gucefPATCHER_CRepositoryPruner.h"
#define GUCEF_PATCHER_CREPOSITORYPRUNER_H
#endif /* GUCEF_PATCHER_CREPOSITORYPRUNER_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYVERIFIER_H
#include "gucefPATCHER_CRepositoryVerifier.h"
#define GUCEF_PATCHER_CREPOSITORYVERIFIER_H
#endif /* GUCEF_PATCHER_CREPOSITORYVERIFIER_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PATCHER_CSOURCETREEWALKER_H
#include "gucefPATCHER_CSourceTreeWalker.h"
#define GUCEF_PATCHER_CSOURCETREEWALKER_H
#endif /* GUCEF_PATCHER_CSOURCETREEWALKER_H ? */

#ifndef GUCEF_PATCHER_CTRANSFERSTAGE_H
#include "gucefPATCHER_CTransferStage.h"
#define GUCEF_PATCHER_CTRANSFERSTAGE_H
#endif /* GUCEF_PATCHER_CTRANSFERSTAGE_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_ITRANSFERREADHOOK_H
#include "gucefPATCHER_ITransferReadHook.h"
#define GUCEF_PATCHER_ITRANSFERREADHOOK_H
#endif /* GUCEF_PATCHER_ITRANSFERREADHOOK_H ? */

#ifndef GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#include "gucefPATCHER_IKeyStatementSource.h"
#define GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H
#endif /* GUCEF_PATCHER_IKEYSTATEMENTSOURCE_H ? */

#ifndef GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#include "gucefPATCHER_IUpdateHealthProbe.h"
#define GUCEF_PATCHER_IUPDATEHEALTHPROBE_H
#endif /* GUCEF_PATCHER_IUPDATEHEALTHPROBE_H ? */

#ifndef GUCEF_PATCHER_IUPDATESTAGELISTENER_H
#include "gucefPATCHER_IUpdateStageListener.h"
#define GUCEF_PATCHER_IUPDATESTAGELISTENER_H
#endif /* GUCEF_PATCHER_IUPDATESTAGELISTENER_H ? */

#ifndef GUCEF_PATCHER_IUPDATETARGETCONTROL_H
#include "gucefPATCHER_IUpdateTargetControl.h"
#define GUCEF_PATCHER_IUPDATETARGETCONTROL_H
#endif /* GUCEF_PATCHER_IUPDATETARGETCONTROL_H ? */

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

GUCEF_PATCHER_EXPORT_C const char* GUCEF_PATCHER_ModuleCompileTimeStamp( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_H ? */
