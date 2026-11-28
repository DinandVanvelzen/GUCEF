/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H
#define GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#include "gucefPRODMANGUI_CProductTexts.h"
#define GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTTEXTS_H ? */

#ifndef GUCEF_PRODMANGUI_MACROS_H
#include "gucefPRODMANGUI_macros.h"
#define GUCEF_PRODMANGUI_MACROS_H
#endif /* GUCEF_PRODMANGUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The global systems of gucefPRODMANGUI: the modules it builds on (gucefCORE, gucefGUI, gucefPRODMAN) are set up first,
 *  then the events of the forms are registered. All module wide state of gucefPRODMANGUI is a member of this class, which
 *  is the table of texts the forms show (GetTexts()); nothing relies on CModule::Load() running.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CPRODMANGuiGlobal
{
    public:

    static CPRODMANGuiGlobal* Instance( void );

    /** The texts of the forms: replace them to localise, see CProductTexts. For the thread of the GUI */
    CProductTexts& GetTexts( void );

    const CProductTexts& GetTexts( void ) const;

    private:

    friend class CModule;

    static void Deinstance( void );

    void Initialize( void );

    CPRODMANGuiGlobal( void );

    ~CPRODMANGuiGlobal();

    CPRODMANGuiGlobal( const CPRODMANGuiGlobal& src );                /**< not implemented */
    CPRODMANGuiGlobal& operator=( const CPRODMANGuiGlobal& src );     /**< not implemented */

    private:

    CProductTexts m_texts;

    static MT::CMutex g_dataLock;
    static CPRODMANGuiGlobal* g_instance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CPRODMANGUIGLOBAL_H ? */
