/*
 *  AssetWorkbenchLib: what the pages of the pack designer ask of the view that holds them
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

#ifndef ASSETWORKBENCHLIB_CIPACKPAGEHOST_H
#define ASSETWORKBENCHLIB_CIPACKPAGEHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  What the pages, bars and panels of the pack designer ask of the view that holds them: which pack, variant, item and step are
 *  shown, to show others, and to run an action. So that a page knows neither the view nor the workbench.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIPackPageHost
{
    public:

    CIPackPageHost( void );
    virtual ~CIPackPageHost();

    /** An action of the pack designer by its id, one of CPackWorkspace; false when it could not be done */
    virtual bool RunPackAction( const CORE::CString& actionId, const CORE::CString& argument = CORE::CString::Empty ) = 0;

    virtual bool IsPackActionEnabled( const CORE::CString& actionId ) const = 0;

    virtual void SelectItem( const CORE::CString& itemId ) = 0;
    virtual void SelectPack( const CORE::CString& packId ) = 0;
    virtual void SelectVariant( const CORE::CString& variant ) = 0;

    /** Empty for none */
    virtual CORE::CString GetShownItem( void ) const = 0;
    virtual CORE::CString GetShownPack( void ) const = 0;
    /** "desktop/high"; empty for all of them */
    virtual CORE::CString GetShownVariant( void ) const = 0;
    /** The step of the plan that is selected in the workflow; empty for none */
    virtual CORE::CString GetShownStep( void ) const = 0;
    /** The entry of the tray that is selected; empty for none */
    virtual CORE::CString GetShownSavedAsset( void ) const = 0;

    private:

    CIPackPageHost( const CIPackPageHost& src );              /**< not implemented */
    CIPackPageHost& operator=( const CIPackPageHost& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CIPACKPAGEHOST_H ? */
