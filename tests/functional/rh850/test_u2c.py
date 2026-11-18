#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
# Copyright (c) 2026 Linumiz

from qemu_test import QemuSystemTest, Asset, wait_for_console_pattern


class RH850U2CMachine(QemuSystemTest):

    ASSET_HELLO = Asset(
        ('https://github.com/linumiz/qemu-rh850/releases/download/'
         'test-assets/zephyr-hello-qemu_rh850_u2c.elf'),
        '81f45a702be14772a63df96fcaef41c1304a32dc174030edf0c87ffd462759c7')

    def test_hello(self):
        self.set_machine('rh850-u2c')
        kernel_path = self.ASSET_HELLO.fetch()

        self.vm.set_console()
        self.vm.add_args('-kernel', kernel_path)
        self.vm.launch()

        wait_for_console_pattern(self, 'Hello World! qemu_rh850_u2c')


if __name__ == '__main__':
    QemuSystemTest.main()
