// @ts-check
import { defineConfig } from 'astro/config';
import starlight from '@astrojs/starlight';

// The site is published as a GitHub "project page" at
// https://zaskar9.github.io/learn-msvc/
export default defineConfig({
	site: 'https://zaskar9.github.io',
	base: '/learn-msvc',
	integrations: [
		starlight({
			title: 'Learn Visual C++ 1.0',
			description:
				'An interactive course on writing Windows 3.1 applications with Microsoft Visual C++ 1.0 and MFC 2.0, for programmers who know modern C++.',
			favicon: '/favicon.svg',
			logo: { src: './src/assets/logo.svg', alt: '' },
			social: [
				{ icon: 'github', label: 'GitHub', href: 'https://github.com/zaskar9/learn-msvc' },
			],
			editLink: {
				baseUrl: 'https://github.com/zaskar9/learn-msvc/edit/main/',
			},
			customCss: ['./src/styles/retro.css'],
			components: {
				// A button in the sidebar hides the course outline; while it is
				// hidden, a bar below the navigation bar shows where you are
				Sidebar: './src/components/Sidebar.astro',
				PageFrame: './src/components/PageFrame.astro',
			},
			head: [
				{
					// Apply a hidden course outline before the page is drawn
					tag: 'script',
					content:
						"try{if(localStorage.getItem('learn-msvc:outline')==='hidden')document.documentElement.setAttribute('data-outline-hidden','')}catch(e){}",
				},
			],
			sidebar: [
				{
					label: 'Start here',
					items: [
						{ label: 'Welcome', slug: 'index' },
						{ label: 'Course outline', slug: 'outline' },
						{ label: 'How the lessons work', slug: 'how-it-works' },
					],
				},
				{
					label: 'Part 0: Setting the stage',
					items: [{ label: '0. Welcome to 1993', slug: 'lessons/00-welcome-to-1993' }],
				},
				{
					label: 'Part I: Windows without MFC',
					items: [
						{ label: '1. Hello, Windows', slug: 'lessons/01-hello-windows' },
						{ label: '2. Living in 16 bits', slug: 'lessons/02-living-in-16-bits' },
						{ label: '3. Painting and resources', slug: 'lessons/03-painting-and-resources' },
					],
				},
				{
					label: 'Part II: MFC 2.0',
					items: [
						{ label: '4. MFC by hand', slug: 'lessons/04-mfc-by-hand' },
						{ label: '5. AppWizard and document/view', slug: 'lessons/05-appwizard-and-document-view' },
						{ label: '6. ClassWizard and command routing', slug: 'lessons/06-classwizard-and-command-routing' },
						{ label: '7. Drawing in views', slug: 'lessons/07-drawing-in-views' },
						{ label: '8. Time and the keyboard', slug: 'lessons/08-time-and-the-keyboard' },
						{ label: '9. Dialogs and windows', slug: 'lessons/09-dialogs' },
						{ label: '10. Dialog data', slug: 'lessons/10-dialog-data' },
						{ label: '11. Objects, collections and files', slug: 'lessons/11-objects-and-files' },
						{ label: '12. Polish', slug: 'lessons/12-polish' },
					],
				},
				{
					label: 'Reference',
					items: [
						{ label: 'Glossary', slug: 'reference/glossary' },
						{ label: 'Win16 API', slug: 'reference/api' },
						{ label: 'MFC 2.0', slug: 'reference/mfc' },
						{ label: 'Period manuals and sources', slug: 'reference/sources' },
					],
				},
			],
		}),
	],
});
