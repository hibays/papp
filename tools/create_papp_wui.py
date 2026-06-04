from os import system, chdir
from pathlib import Path
from shutil import rmtree
from subprocess import Popen

import streamlit as st


import icoextract


def main(app_name=None, *, icon=None):
	st.set_page_config(page_title='Create PortableApp', page_icon='icon.ico')
	st.title('Create PortableApp')

	st.button('🚀 Create 🚀', width="stretch")


if __name__ == '__main__':
	main()
