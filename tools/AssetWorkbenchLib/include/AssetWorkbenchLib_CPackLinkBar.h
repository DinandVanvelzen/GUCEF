/*
 *  AssetWorkbenchLib: the bar that says which item a source is looked for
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

#ifndef ASSETWORKBENCHLIB_CPACKLINKBAR_H
#define ASSETWORKBENCHLIB_CPACKLINKBAR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#include "AssetWorkbenchLib_CPackPageForm.h"
#define ASSETWORKBENCHLIB_CPACKPAGEFORM_H
#endif /* ASSETWORKBENCHLIB_CPACKPAGEFORM_H ? */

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
 *  A line above the workspaces while a project is open: the item that a source is looked for with its note, how many items
 *  have none, the steps to the next and the previous of them, "Link" for the asset that is shown and the way back to the item.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackLinkBar : public CPackPageForm
{
    public:

    CPackLinkBar( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackLinkBar() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CWidget* placeholder ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Refresh( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The asset that "Link" links, for its tooltip; empty when none is shown */
    void SetShownAsset( const CORE::CString& vfsPath );

    /** What a link led to, until the item that is looked for changes; empty for none */
    void SetMessage( const CORE::CString& message );

    /** What the bar says */
    CORE::CString GetText( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackLinkBar( const CPackLinkBar& src );              /**< not implemented */
    CPackLinkBar& operator=( const CPackLinkBar& src );   /**< not implemented */

    GUI::CWidget* m_text;
    GUI::CWidget* m_count;
    GUI::CWidget* m_link;
    GUI::CWidget* m_undo;
    CORE::CString m_shownAsset;
    CORE::CString m_message;
    CORE::CString m_messageItem;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKLINKBAR_H ? */
