/*
 *  AssetWorkbenchLib: the clip library browser: clips by profile, tag and text, as a form
 *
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

#ifndef ASSETWORKBENCHLIB_CCLIPLIBRARYFORM_H
#define ASSETWORKBENCHLIB_CCLIPLIBRARYFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H
#include "gucefANIMATION_CAnimationClipLibrary.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The clip library browser: the clips of a CAnimationClipLibrary filtered by rig
 *  profile, tag (the tag tree of the profile with the number of clips) and words, one row per clip with its profile, tags,
 *  length, loop and root motion. Preview asks to play the selected clip on the model (PreviewRequestedEvent with its VFS
 *  path); Edit copy asks to author a copy of it (EditRequestedEvent); Rescan and Close are events too. The library is not owned and must outlive the form.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CClipLibraryForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent PreviewRequestedEvent;    /**< TCloneableString: the VFS path of the clip */
    static const CORE::CEvent RescanRequestedEvent;
    static const CORE::CEvent CloseRequestedEvent;
    static const CORE::CEvent EditRequestedEvent;       /**< TCloneableString: the VFS path of the clip to edit a copy of */
    static void RegisterEvents( void );

    CClipLibraryForm( void );
    explicit CClipLibraryForm( GUI::CIGUIContext* context );
    virtual ~CClipLibraryForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** The library the form lists; NULL for none */
    void SetLibrary( const ANIMATION::CAnimationClipLibrary* library );

    /** Lists the profiles, the tags and the clips again (after a rescan) */
    void Refresh( void );

    /** The filters, as the user sets them: a profile ("" for any), a tag prefix ("" for any) and words */
    void SetFilter( const CORE::CString& profileId, const CORE::CString& tagPrefix, const CORE::CString& text );

    /** The clips the filters let through, in the order of the rows */
    const ANIMATION::CAnimationClipLibrary::TEntryVector& GetShownClips( void ) const;

    /** Selects the row of a clip by its path, or by a word of its name; false when none is shown */
    bool SelectClip( const CORE::CString& pathOrName );

    /** The VFS path of the selected clip, empty for none */
    CORE::CString GetSelectedPath( void ) const;

    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /** Presses a button as a click does: "Preview", "Rescan" or "Close" (tests, scripts) */
    bool Press( const CORE::CString& button );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CClipLibraryForm > TEventCallback;

    void OnFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRowSelected( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void ShowProfiles( void );
    void ShowTags( void );
    void ShowClips( void );
    void ReadFilters( void );

    CClipLibraryForm( const CClipLibraryForm& src );
    CClipLibraryForm& operator=( const CClipLibraryForm& src );

    private:

    const ANIMATION::CAnimationClipLibrary* m_library;
    CORE::CString::StringVector m_profiles;     /**< the items of the profile choice after "Any profile" */
    CORE::CString::StringVector m_tags;         /**< the tag paths of the tag choice after "Any tag" */
    ANIMATION::CAnimationClipLibrary::TEntryVector m_shown;
    CORE::CString m_profileId;
    CORE::CString m_tagPrefix;
    CORE::CString m_text;
    Int32 m_selected;
    bool m_showing;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CCLIPLIBRARYFORM_H ? */
