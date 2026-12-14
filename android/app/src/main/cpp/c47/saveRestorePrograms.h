// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The C47 Authors

/**
 * \file saveRestorePrograms.h
 */
#if !defined(SAVERESTOREPROGRAMS_H)
  #define SAVERESTOREPROGRAMS_H

  void fnSaveProgram    (uint16_t label);
  void fnExportProgram  (uint16_t label);
  void fnLoadProgram    (uint16_t unusedButMandatoryParameter);
  void fnSaveAllPrograms(uint16_t unusedButMandatoryParameter);

  uint32_t programBytesOfLabel(uint16_t label, const uint8_t **start, uint32_t *version);
  bool_t   loadProgramBytes   (const uint8_t *bytes, uint32_t pgmSizeInByte, uint32_t version);
  uint8_t *reserveProgramBytes(uint32_t pgmSizeInByte);
  void     releaseProgramBytes(void);
  void     trimProgramBytes   (void);

#endif // !SAVERESTOREPROGRAMS_H
