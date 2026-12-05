/*
 *  gucefAUDIO_TestApp: GUCEF test application for the AUDIO module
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

#ifndef GUCEF_AUDIO_TESTAPP_TESTAUDIOPCMSTREAMCONVERTER_H
#define GUCEF_AUDIO_TESTAPP_TESTAUDIOPCMSTREAMCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The PCM stream converter that turns a stream of PCM block by block into mono float at another sample rate: the output
 *  frame count of a resampled stream, the equality of the output for any way of cutting the stream into blocks, the mix
 *  down of the channels, the level of a tone that is resampled, the formats and rates that Configure rejects and a Reset
 *  that starts a stream as fresh as a new instance.
 */
void
PerformAudioPcmStreamConverterTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUDIO_TESTAPP_TESTAUDIOPCMSTREAMCONVERTER_H ? */
