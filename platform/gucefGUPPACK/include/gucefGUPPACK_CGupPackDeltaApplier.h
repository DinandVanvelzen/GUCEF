/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#define GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#include "gucefGUPPACK_CGupPackDeltaReader.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#include "gucefGUPPACK_IGupPackRootSource.h"
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#include "gucefGUPPACK_CGupPackUpdateSettings.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATESETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H
#include "gucefGUPPACK_CGupPackUpdateOutcome.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEOUTCOME_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The block level updater: applies a delta pack to an installed pack or tree, journaled, with an atomic switch, crash
 *  recoverable. It holds no content key and needs none, except where the delta's blocks are sealed and the base is not
 *  a pack (the blocks of the base are then made again, which needs the key).
 *
 *  The procedure, for a pack and for a tree:
 *   1. a journal of an earlier update that was cut is recovered first (Recover());
 *   2. the installed version is identified (the digest of the signed root of a pack, the content catalog digest of
 *      anything else) and checked against the binding of the delta with CheckBase(); a different pack, another
 *      generation and other content are three different refusals, and nothing has been written yet;
 *   3. the delta has to be verified (the policy that it was loaded with), and for a pack as result it has to carry the
 *      signed index of the result, which is verified against the trust anchors;
 *   4. the new version is made beside the installed one, in "<target>.guppackstage": for a pack from the signed index
 *      and the stored blocks, by block id, of the installed pack and of the delta (sealed blocks are moved, never opened);
 *      for a tree from the instructions and the blocks, file by file;
 *   5. it is verified: a pack against the signed root of the carried index (the new pack is loaded under the policy and its
 *      root digest is that of the result version), a tree against the content catalog digest of the result version, and
 *      every file against the content digest that the delta gives;
 *   6. the journal is written as "prepared" with the files to move, and the files are moved: the old ones to
 *      "<target>.guppackbackup" and the new ones into place, the journal is marked committed, and the work files and the
 *      journal are removed. The only file of an update, a pack in the single file layout, is replaced by one rename.
 *  A cut at any moment ends, at the next Recover(), in the old version or in the new one, never in a mixture. A
 *  cancellation up to the switch (IGupPackUpdateObserver::OnProgress()) and every failure up to the switch leave the
 *  installed version exactly as it was.
 *
 *  The asynchronous forms run the same procedure as a task of the task manager and hand back a future of gucefCORE; the
 *  outcome is read from the outcome object when the future is ready, and RequestCancellation() on the future cancels.
 *
 *  What is not done: the result of a delta that is a signed pack is only applied to a pack, a tree is not turned into a
 *  signed pack; the attributes of a file (its modification time) are not set on a tree; and the files that are made are
 *  not synced to storage one by one, the journal and the renames are (a power loss can lose the staged data, the
 *  recovery then finds the stage damaged and takes the update back).
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaApplier
{
    public:

    /** reads a delta pack from a file through the file access of the settings, under the policy of the settings; a NULL pointer with the reason when it is not accepted */
    static TGupPackDeltaReaderPtr LoadDelta( const CORE::CString& deltaPath, const CGupPackUpdateSettings& settings, CORE::CString& error );

    /**
     *  Applies the delta to the pack with the index file at 'packPath'.
     *  @param outputPackPath where the new pack is made; empty to update the installed pack in place
     */
    static bool ApplyToPack( const TGupPackDeltaReaderPtr& delta     ,
                             const CORE::CString& packPath           ,
                             const CORE::CString& outputPackPath     ,
                             const CGupPackUpdateSettings& settings  ,
                             CGupPackUpdateOutcome& outcome          );

    /**
     *  Applies the delta to a base that is a directory or a pack, and makes a directory tree. The result of the delta must not
     *  be a signed pack.
     *  @param base the version that the delta applies to, as a root (a directory, a pack); read, never changed
     *  @param baseDirectory the directory of the base when it is a directory that can be updated in place, else empty
     *  @param outputDirectory where the new tree is made; empty, or equal to baseDirectory, to update the directory in place.
     *         A directory that is not the base must not exist
     */
    static bool ApplyToTree( const TGupPackDeltaReaderPtr& delta     ,
                             IGupPackRootSource& base                ,
                             const CORE::CString& baseDirectory      ,
                             const CORE::CString& outputDirectory    ,
                             const CGupPackUpdateSettings& settings  ,
                             CGupPackUpdateOutcome& outcome          );

    /**
     *  Completes or takes back an update of the path (the index file of a pack, or a directory) that was cut: a journal that
     *  is "begun" is taken back, one that is "prepared" is completed when its new files are all there and taken back when
     *  they are not, one that is "committed" is finished. Nothing is done when there is no journal.
     */
    static bool Recover( const CORE::CString& path, const CGupPackUpdateSettings& settings, CGupPackUpdateOutcome& outcome );

    /** ApplyToPack() as a task of the task manager; the outcome object is filled in before the future is ready */
    static CORE::CFutureResult ApplyToPackAsync( const TGupPackDeltaReaderPtr& delta     ,
                                                 const CORE::CString& packPath           ,
                                                 const CORE::CString& outputPackPath     ,
                                                 const CGupPackUpdateSettings& settings  ,
                                                 TGupPackUpdateOutcomePtr& outcome       );

    /** ApplyToTree() as a task; the base root has to stay alive until the future is ready */
    static CORE::CFutureResult ApplyToTreeAsync( const TGupPackDeltaReaderPtr& delta     ,
                                                 IGupPackRootSource& base                ,
                                                 const CORE::CString& baseDirectory      ,
                                                 const CORE::CString& outputDirectory    ,
                                                 const CGupPackUpdateSettings& settings  ,
                                                 TGupPackUpdateOutcomePtr& outcome       );

    private:

    CGupPackDeltaApplier( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H ? */
