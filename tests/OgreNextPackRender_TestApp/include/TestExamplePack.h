/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#ifndef TESTEXAMPLEPACK_H
#define TESTEXAMPLEPACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Builds a pack from the cube of the example project of the pack designer and the media of the engine modules */
class CExamplePack
{
    public:

    CExamplePack( void );

    /** Removes the files */
    ~CExamplePack();

    /** Converts, cooks for OgreNext and packs; the path of the pack on the disk, empty when it fails */
    GUCEF::CORE::CString Build( void );

    private:

    CExamplePack( const CExamplePack& src );                /**< not implemented */
    CExamplePack& operator=( const CExamplePack& src );     /**< not implemented */

    GUCEF::CORE::CString m_folder;      /**< on the disk */
};

/*-------------------------------------------------------------------------*/

#endif /* TESTEXAMPLEPACK_H ? */
